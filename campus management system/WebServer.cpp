#include "WebServer.hpp"

#include "third_party/httplib.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <mutex>

#include "Campus.hpp"
#include "JsonWriter.hpp"
#include "RegularBookingStrategy.hpp"
#include "InstructorBookingStrategy.hpp"
#include "SpecialEventBookingStrategy.hpp"

using namespace std;

namespace fs = filesystem;

namespace {
    // The HTTP layer translates requests into calls on the campus objects.
    // Every rule lives in the C++ classes; nothing here decides an outcome.

    const char* preferenceKey(NotificationType type) {
        switch (type) {
        case NotificationType::Email: return "email";
        case NotificationType::SMS: return "sms";
        case NotificationType::InApp: return "inapp";
        }
        return "inapp";
    }

    bool parsePreference(const string& key, NotificationType& type) {
        if (key == "email") { type = NotificationType::Email; return true; }
        if (key == "sms") { type = NotificationType::SMS; return true; }
        if (key == "inapp") { type = NotificationType::InApp; return true; }
        return false;
    }

    unique_ptr<BookingStrategy> strategyFor(const string& key) {
        if (key == "regular") return make_unique<RegularBookingStrategy>();
        if (key == "instructor") return make_unique<InstructorBookingStrategy>();
        if (key == "event") return make_unique<SpecialEventBookingStrategy>();
        return nullptr;
    }

    // Thrown when a request is missing a field or has a malformed one.
    struct BadRequest {
        string message;
    };

    string param(const httplib::Request& req, const string& name) {
        if (!req.has_param(name) || req.get_param_value(name).empty()) {
            throw BadRequest{ "Missing field: " + name + "." };
        }
        return req.get_param_value(name);
    }

    int intParam(const httplib::Request& req, const string& name) {
        string text = param(req, name);
        try {
            size_t used = 0;
            int number = stoi(text, &used);
            if (used == text.size()) {
                return number;
            }
        } catch (const invalid_argument&) {
        } catch (const out_of_range&) {
        }
        throw BadRequest{ name + " must be a whole number." };
    }

    void writeStudents(JsonWriter& json, Campus& campus) {
        json.key("students").beginArray();
        for (const auto& student : campus.getStudents()) {
            json.beginObject()
                .key("id").value(student->getStudentID())
                .key("name").value(student->getName())
                .key("email").value(student->getEmail())
                .key("preference").value(preferenceKey(student->getNotificationPreference()));

            json.key("courses").beginArray();
            for (const auto& course : campus.getCourses()) {
                for (const Student* enrolled : course->getEnrolledStudents()) {
                    if (enrolled == student.get()) {
                        json.value(course->getCourseCode());
                    }
                }
            }
            json.endArray();

            json.key("inbox").beginArray();
            for (const Delivery& delivery : student->getInbox()) {
                json.beginObject()
                    .key("channel").value(delivery.channel)
                    .key("recipient").value(delivery.recipient)
                    .key("message").value(delivery.message)
                    .endObject();
            }
            json.endArray();

            json.endObject();
        }
        json.endArray();
    }

    void writeCourses(JsonWriter& json, Campus& campus) {
        json.key("courses").beginArray();
        for (const auto& course : campus.getCourses()) {
            const Instructor* instructor = course->getInstructor();
            json.beginObject()
                .key("code").value(course->getCourseCode())
                .key("title").value(course->getTitle())
                .key("schedule").value(course->getSchedule())
                .key("previousSchedule").value(course->getPreviousSchedule())
                .key("capacity").value(course->getMaxStudents())
                .key("instructor").value(instructor ? instructor->getName() : "");

            json.key("students").beginArray();
            for (const Student* enrolled : course->getEnrolledStudents()) {
                json.value(enrolled->getStudentID());
            }
            json.endArray();

            json.endObject();
        }
        json.endArray();
    }

    void writeRooms(JsonWriter& json, Campus& campus) {
        json.key("classrooms").beginArray();
        for (const Classroom& room : campus.getClassrooms()) {
            json.beginObject()
                .key("room").value(room.getRoomNumber())
                .key("building").value(room.getBuilding())
                .key("capacity").value(room.getCapacity())
                .endObject();
        }
        json.endArray();

        json.key("reservations").beginArray();
        for (const Reservation& reservation : campus.getBookingManager().getReservations()) {
            json.beginObject()
                .key("room").value(reservation.roomNumber)
                .key("timeSlot").value(reservation.timeSlot)
                .key("strategy").value(reservation.strategyName)
                .key("attendees").value(reservation.attendees)
                .endObject();
        }
        json.endArray();
    }

    void writeState(JsonWriter& json, Campus& campus) {
        json.beginObject();
        writeStudents(json, campus);
        writeCourses(json, campus);
        writeRooms(json, campus);
        json.endObject();
    }

    // Every API answer has the same shape: ok, message, optional event, state.
    // The event callback writes the event object; it may be empty.
    template <typename WriteEvent>
    void reply(httplib::Response& res, Campus& campus, bool ok, const string& message, WriteEvent writeEvent) {
        JsonWriter json;
        json.beginObject()
            .key("ok").value(ok)
            .key("message").value(message);
        writeEvent(json);
        json.key("state");
        writeState(json, campus);
        json.endObject();
        res.set_content(json.str(), "application/json");
    }

    void reply(httplib::Response& res, Campus& campus, bool ok, const string& message) {
        reply(res, campus, ok, message, [](JsonWriter&) {});
    }

    template <typename Guard>
    void addCampusRoutes(httplib::Server& server, Campus& campus, Guard guarded) {
        server.Get("/api/state", guarded([&](const httplib::Request&, httplib::Response& res) {
            reply(res, campus, true, "");
        }));

        server.Post("/api/reset", guarded([&](const httplib::Request&, httplib::Response& res) {
            campus.reset();
            reply(res, campus, true, "Sample data restored.");
        }));

        server.Post("/api/students", guarded([&](const httplib::Request& req, httplib::Response& res) {
            NotificationType preference;
            if (!parsePreference(param(req, "preference"), preference)) {
                throw BadRequest{ "Preference must be email, sms or inapp." };
            }
            Student& student = campus.addStudent(param(req, "name"), param(req, "email"), preference);
            reply(res, campus, true, student.getName() + " added as #" + to_string(student.getStudentID()) + ".");
        }));

        server.Post("/api/students/preference", guarded([&](const httplib::Request& req, httplib::Response& res) {
            Student* student = campus.findStudent(intParam(req, "studentId"));
            NotificationType preference;
            if (!student) {
                throw BadRequest{ "No student with that ID." };
            }
            if (!parsePreference(param(req, "preference"), preference)) {
                throw BadRequest{ "Preference must be email, sms or inapp." };
            }
            student->setNotificationPreference(preference);
            reply(res, campus, true, student->getName() + "'s notification preference changed.");
        }));
    }

    template <typename Guard>
    void addCourseRoutes(httplib::Server& server, Campus& campus, Guard guarded) {
        server.Post("/api/enroll", guarded([&](const httplib::Request& req, httplib::Response& res) {
            Student* student = campus.findStudent(intParam(req, "studentId"));
            Course* course = campus.findCourse(param(req, "courseCode"));
            if (!student || !course) {
                throw BadRequest{ "Unknown student or course." };
            }

            switch (course->enrollStudent(*student)) {
            case EnrollResult::Enrolled:
                reply(res, campus, true, student->getName() + " enrolled in " + course->getCourseCode() +
                    " and now follows its schedule changes.");
                break;
            case EnrollResult::AlreadyEnrolled:
                reply(res, campus, false, student->getName() + " is already enrolled in " + course->getCourseCode() + ".");
                break;
            case EnrollResult::CourseFull:
                reply(res, campus, false, course->getCourseCode() + " is full (" +
                    to_string(course->getMaxStudents()) + " of " + to_string(course->getMaxStudents()) + " seats taken).");
                break;
            }
        }));

        server.Post("/api/unenroll", guarded([&](const httplib::Request& req, httplib::Response& res) {
            Course* course = campus.findCourse(param(req, "courseCode"));
            int studentID = intParam(req, "studentId");
            Student* student = campus.findStudent(studentID);
            if (!student || !course) {
                throw BadRequest{ "Unknown student or course." };
            }

            bool removed = course->unenrollStudent(studentID);
            reply(res, campus, removed, removed
                ? student->getName() + " left " + course->getCourseCode() + " and will no longer be notified."
                : student->getName() + " is not enrolled in " + course->getCourseCode() + ".");
        }));

        server.Post("/api/schedule", guarded([&](const httplib::Request& req, httplib::Response& res) {
            Course* course = campus.findCourse(param(req, "courseCode"));
            if (!course) {
                throw BadRequest{ "Unknown course." };
            }

            if (!course->setSchedule(param(req, "schedule"))) {
                reply(res, campus, false, course->getCourseCode() + " already meets at " + course->getSchedule() +
                    "; nobody was notified.");
                return;
            }

            const auto& notified = course->getEnrolledStudents();
            reply(res, campus, true,
                course->getCourseCode() + " moved to " + course->getSchedule() + "; " +
                to_string(notified.size()) + " enrolled students notified.",
                [&](JsonWriter& json) {
                    json.key("event").beginObject()
                        .key("type").value("schedule")
                        .key("course").value(course->getCourseCode())
                        .key("from").value(course->getPreviousSchedule())
                        .key("to").value(course->getSchedule());

                    json.key("deliveries").beginArray();
                    for (const Student* student : notified) {
                        const Delivery& delivery = student->getInbox().back();
                        json.beginObject()
                            .key("studentId").value(student->getStudentID())
                            .key("name").value(student->getName())
                            .key("channel").value(delivery.channel)
                            .key("recipient").value(delivery.recipient)
                            .endObject();
                    }
                    json.endArray();

                    json.endObject();
                });
        }));
    }

    template <typename Guard>
    void addBookingRoutes(httplib::Server& server, Campus& campus, Guard guarded) {
        server.Post("/api/book", guarded([&](const httplib::Request& req, httplib::Response& res) {
            const Classroom* room = campus.findClassroom(param(req, "room"));
            unique_ptr<BookingStrategy> strategy = strategyFor(param(req, "strategy"));
            if (!room) {
                throw BadRequest{ "Unknown room." };
            }
            if (!strategy) {
                throw BadRequest{ "Strategy must be regular, instructor or event." };
            }

            int attendees = intParam(req, "attendees");
            int days = intParam(req, "days");
            string timeSlot = param(req, "timeSlot");

            campus.getBookingManager().setStrategy(move(strategy));
            BookingResult result = campus.getBookingManager().bookClassroom(*room, attendees, days, timeSlot);

            reply(res, campus, result.approved, result.reason, [&](JsonWriter& json) {
                json.key("event").beginObject()
                    .key("type").value("booking")
                    .key("approved").value(result.approved)
                    .key("strategy").value(result.strategyName)
                    .key("reason").value(result.reason)
                    .key("room").value(room->getRoomNumber())
                    .key("timeSlot").value(timeSlot)
                    .key("attendees").value(attendees)
                    .key("days").value(days)
                    .endObject();
            });
        }));
    }

    fs::path findWebRoot() {
        for (const char* candidate : { "web", "campus management system/web", "../web", "../../web" }) {
            if (fs::exists(fs::path(candidate) / "index.html")) {
                return fs::path(candidate);
            }
        }
        return {};
    }
}

int runWebServer(Campus& campus, bool openBrowser) {
    fs::path webRoot = findWebRoot();
    if (webRoot.empty()) {
        cerr << "Could not find the web/ folder. Run the program from the project folder "
             << "(the one that contains web/index.html).\n";
        return 1;
    }

    httplib::Server server;
    mutex campusLock; // the server answers on several threads; the campus is shared

    server.set_mount_point("/", webRoot.string());

    // Wraps a handler: takes the lock and turns BadRequest into a 400 answer.
    auto guarded = [&](auto handler) {
        return [&, handler](const httplib::Request& req, httplib::Response& res) {
            lock_guard<mutex> lock(campusLock);
            try {
                handler(req, res);
            } catch (const BadRequest& error) {
                res.status = 400;
                reply(res, campus, false, error.message);
            }
        };
    };

    addCampusRoutes(server, campus, guarded);
    addCourseRoutes(server, campus, guarded);
    addBookingRoutes(server, campus, guarded);

    for (int port = 8080; port < 8090; ++port) {
        if (!server.bind_to_port("127.0.0.1", port)) {
            continue;
        }

        string url = "http://localhost:" + to_string(port);
        cout << "Campus Management System is running at " << url << '\n'
             << "Serving the UI from " << fs::absolute(webRoot).string() << '\n'
             << "Press Ctrl+C to stop. (Run with --demo for the console tests.)" << endl;

#ifdef _WIN32
        if (openBrowser) {
            system(("start \"\" " + url).c_str());
        }
#endif

        server.listen_after_bind();
        return 0;
    }

    cerr << "Ports 8080 to 8089 are all in use. Close the other program and try again.\n";
    return 1;
}
