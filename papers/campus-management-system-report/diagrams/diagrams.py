"""Describes every UML diagram of the report and renders them to PNG.

Run:  python diagrams.py            (writes ../figures/*.png and the .svg sources here)
Needs Chrome (or set CHROME to a Chromium-based browser) for SVG -> PNG.
"""

import os
import subprocess
import sys
from pathlib import Path

from uml import GREY_DARK, GREY_LIGHT, INK, RED_TINT, Box, Edge, Sequence, class_diagram, svg_document, svg_text, tree_edges

HERE = Path(__file__).parent
FIGURES = HERE.parent / "figures"
CHROME_CANDIDATES = [
    os.environ.get("CHROME", ""),
    os.path.expandvars(r"%LOCALAPPDATA%\Google\Chrome\Application\chrome.exe"),
    r"C:\Program Files\Google\Chrome\Application\chrome.exe",
    r"C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe",
]


def observer():
    subject = Box("CourseSubject", 30, 40, stereo="interface", ops=[
        "~+registerObserver(o: CourseObserver*)", "~+removeObserver(o: CourseObserver*)", "~+notifyObservers()"],
        role="Subject")
    observer_if = Box("CourseObserver", 470, 40, stereo="interface", ops=[
        "~+update(code, title, schedule: string)"], role="Observer")
    course = Box("Course", 30, 230, role="ConcreteSubject", highlight=True, attrs=[
        "-courseCode_, title_: string", "-schedule_, previousSchedule_: string", "-maxStudents_: int",
        "-observers_: vector<CourseObserver*>"], ops=[
        "+setSchedule(s: string): bool", "+enrollStudent(s: Student&): EnrollResult",
        "+unenrollStudent(id: int): bool", "+registerObserver(o)", "+removeObserver(o)", "+notifyObservers()"])
    student = Box("Student", 470, 230, role="ConcreteObserver", highlight=True, attrs=[
        "-studentID_: int", "-name_, email_: string", "-notificationPreference_: NotificationType",
        "-inbox_: vector<Delivery>"], ops=["+update(code, title, schedule: string)", "+getInbox(): vector<Delivery>"])
    edges = [
        Edge(course, "t", subject, "b", "realize", s_frac=0.3, d_frac=0.3),
        Edge(student, "t", observer_if, "b", "realize", s_frac=0.4, d_frac=0.4),
        Edge(course, "r", observer_if, "b", "aggregate", s_frac=0.14, d_frac=0.15,
             via=[(courseright := course.x + course.w + 40, course.y + course.h * 0.14),
                  (courseright, observer_if.y + observer_if.h + 30),
                  (observer_if.x + observer_if.w * 0.15, observer_if.y + observer_if.h + 30)],
             labels=[("observers  0..*", courseright + 6, course.y + course.h * 0.14 - 6)]),
        Edge(course, "r", student, "l", "aggregate", s_frac=0.62, d_frac=0.62,
             labels=[("enrolledStudents  0..*", course.x + course.w + 30, course.y + course.h * 0.62 - 6)]),
    ]
    notes = [("notifyObservers(): for each o in observers: o.update(courseCode, title, schedule)",
              30, course.y + course.h + 28)]
    return class_diagram([subject, observer_if, course, student], edges, notes)


SEND = "+send(to: Contact, message: string): Delivery"


def factory():
    client = Box("Student", 30, 40, role="Client", ops=["+update(code, title, schedule)"])
    creator = Box("NotificationFactory", 330, 40, role="Factory", highlight=True,
                  ops=["_+createNotification(type: NotificationType): unique_ptr<Notification>"])
    kinds = Box("NotificationType", 30, 175, stereo="enumeration", attrs=["Email", "SMS", "InApp"])
    product = Box("Notification", 0, 210, stereo="interface", role="Product", ops=["~" + SEND])
    product.x = creator.x + creator.w / 2 - product.w / 2
    concrete = []
    x = 260
    for name in ("EmailNotification", "SMSNotification", "InAppNotification"):
        box = Box(name, x, 400, role="ConcreteProduct", highlight=True, ops=["+send(to, message): Delivery"])
        concrete.append(box)
        x += box.w + 30
    edges = [
        Edge(client, "r", creator, "l", "depend", labels=[("«use»", client.x + client.w + 14, 60)]),
        Edge(creator, "b", kinds, "r", "depend", s_frac=0.12, via=[(creator.x + creator.w * 0.12, kinds.y + kinds.h / 2)]),
        Edge(creator, "b", product, "t", "depend", labels=[("«create»", creator.x + creator.w / 2 + 8, 150)]),
    ] + tree_edges(concrete, product, "realize")
    notes = [("Each product picks its own recipient: Email uses the address, SMS the student ID, In-App the name.",
              260, 400 + concrete[0].h + 28)]
    return class_diagram([client, creator, kinds, product, *concrete], edges, notes)


def decorator():
    component = Box("Notification", 300, 40, stereo="interface", role="Component", ops=["~" + SEND])
    concrete = []
    x = 30
    for name in ("EmailNotification", "SMSNotification", "InAppNotification"):
        box = Box(name, x, 250, role="ConcreteComponent", ops=["+send(to, message)"])
        concrete.append(box)
        x += box.w + 22
    base = Box("NotificationDecorator", x + 40, 230, role="Decorator", highlight=True,
               attrs=["#notification_: unique_ptr<Notification>"],
               ops=["+NotificationDecorator(wrapped: unique_ptr<Notification>)", "+" + SEND[1:]])
    important = Box("ImportantNotificationDecorator", base.x - 150, 440, role="ConcreteDecorator", highlight=True,
                    ops=["+send(to, message): Delivery"])
    stamp = Box("TimestampNotificationDecorator", important.x + important.w + 30, 440, role="ConcreteDecorator",
                highlight=True, ops=["+send(to, message): Delivery"])
    wrap_x = base.x + base.w + 30
    edges = tree_edges(concrete, component, "realize", d_frac=0.3) + [
        Edge(base, "t", component, "b", "realize", s_frac=0.3, d_frac=0.8),
        Edge(base, "r", component, "r", "compose", s_frac=0.3,
             via=[(wrap_x, base.y + base.h * 0.3), (wrap_x, component.y + component.h / 2)],
             labels=[("wraps  1", wrap_x + 6, (base.y + component.y + component.h) / 2)]),
    ] + tree_edges([important, stamp], base, "inherit")
    notes = [('Important: forwards "[IMPORTANT] " + message.   Timestamp: forwards message + "Sent at: <date time>".',
              important.x - 230, important.y + important.h + 28),
             ("Student::update wraps the factory's product:  Important( Timestamp( Email | SMS | InApp ) )",
              important.x - 230, important.y + important.h + 48)]
    return class_diagram([component, *concrete, base, important, stamp], edges, notes)


def strategy():
    context = Box("BookingManager", 30, 40, role="Context", highlight=True,
                  attrs=["-strategy_: unique_ptr<BookingStrategy>", "-reservations_: vector<Reservation>"],
                  ops=["+setStrategy(s: unique_ptr<BookingStrategy>)",
                       "+bookClassroom(room, attendees, days, slot): BookingResult",
                       "+getReservations(): vector<Reservation>"])
    abstract = Box("BookingStrategy", context.x + context.w + 110, 40, abstract=True, role="Strategy",
                   ops=["~+book(room: Classroom, attendees: int, days: int): BookingDecision", "~+name(): string",
                        "_#checkCapacity(room: Classroom, attendees: int): BookingDecision"])
    concrete = []
    x = 30
    for name, rule in (("RegularBookingStrategy", "1 to 14 days ahead"),
                       ("InstructorBookingStrategy", "0 to 60 days ahead"),
                       ("SpecialEventBookingStrategy", "7 to 90 days ahead")):
        box = Box(name, x, 300, role=f"ConcreteStrategy · {rule}", highlight=True,
                  ops=["+book(room, attendees, days): BookingDecision", "+name(): string"])
        concrete.append(box)
        x += box.w + 30
    room = Box("Classroom", 30, 0, attrs=["-roomNumber_, building_: string", "-capacity_: int"],
               ops=["+getCapacity(): int"])
    room.y = context.y + context.h + 40
    edges = [
        Edge(context, "r", abstract, "l", "compose", s_frac=0.25, d_frac=0.25,
             labels=[("strategy  1", context.x + context.w + 22, context.y + context.h * 0.25 - 6)]),
        Edge(context, "b", room, "t", "depend", s_frac=0.2, d_frac=0.3,
             labels=[("«use»", context.x + context.w * 0.2 + 8, room.y - 12)]),
    ]
    for box in concrete:
        box.y = max(box.y, room.y + room.h + 60)
    edges += tree_edges(concrete, abstract, "inherit")
    return class_diagram([context, abstract, *concrete, room], edges)


def full_class():
    """Every class with its main relationships; members are left to the pattern diagrams."""
    campus = Box("Campus", 400, 30, highlight=True,
                 attrs=["-students_, courses_, classrooms_, instructors_", "-bookingManager_: BookingManager"],
                 ops=["+reset()", "+findStudent / findCourse / findClassroom()"])
    web = Box("WebServer", 30, 45, stereo="module", ops=["+runWebServer(campus, openBrowser)"])
    demo = Box("ConsoleDemo", 0, 45, stereo="module", ops=["+runConsoleDemo()"])
    demo.x = campus.x + campus.w + 60
    row_b, row_c, row_d, row_e = 250, 350, 470, 580
    instructor = Box("Instructor", 30, row_b)
    course = Box("Course", 190, row_b, highlight=True)
    student = Box("Student", 380, row_b, highlight=True)
    room = Box("Classroom", 780, row_b)
    manager = Box("BookingManager", 1060, row_b, highlight=True)
    subject = Box("CourseSubject", 0, row_c, stereo="interface")
    observer_if = Box("CourseObserver", 0, row_c, stereo="interface")
    factory_box = Box("NotificationFactory", 540, row_c, highlight=True)
    notif = Box("Notification", 790, row_c, stereo="interface")
    strat = Box("BookingStrategy", 0, row_c, abstract=True)
    channels = Box("Email / SMS / InApp", 600, row_d, stereo="3 classes")
    deco = Box("NotificationDecorator", 800, row_d, highlight=True)
    deco_kids = Box("Important / Timestamp", 0, row_e, stereo="2 classes")
    strat_kids = Box("Regular / Instructor / SpecialEvent", 0, row_d, stereo="3 classes")

    def centre_under(box, above):
        box.x = above.x + above.w / 2 - box.w / 2

    centre_under(subject, course)
    centre_under(observer_if, student)
    centre_under(strat, manager)
    centre_under(strat_kids, strat)
    centre_under(deco_kids, deco)

    bus_y = row_b - 40
    hub = (campus.x + campus.w / 2, campus.y + campus.h)
    owned = [instructor, course, student, room, manager]
    edges = [Edge(campus, "b", box, "t", "compose", via=[(hub[0], bus_y), (box.x + box.w / 2, bus_y)])
             for box in owned]
    wrap_x = deco.x + deco.w + 24
    edges += [
        Edge(web, "r", campus, "l", "depend", labels=[("«use»", web.x + web.w + 8, web.y + web.h / 2 - 6)]),
        Edge(demo, "l", campus, "r", "depend", labels=[("«use»", campus.x + campus.w + 34, demo.y + demo.h / 2 - 6)]),
        Edge(course, "b", subject, "t", "realize"),
        Edge(student, "b", observer_if, "t", "realize"),
        Edge(course, "r", student, "l", "aggregate", labels=[("0..*", student.x - 34, course.y + 14)]),
        Edge(course, "l", instructor, "r", "assoc"),
        Edge(student, "r", factory_box, "t", "depend",
             labels=[("«use»", student.x + student.w + 8, student.y + student.h / 2 - 6)]),
        Edge(factory_box, "b", channels, "t", "depend", s_frac=0.6, d_frac=0.3,
             labels=[("«create»", factory_box.x + factory_box.w * 0.6 + 6, row_d - 30)]),
        Edge(deco, "r", notif, "r", "compose", s_frac=0.5,
             via=[(wrap_x, deco.y + deco.h / 2), (wrap_x, notif.y + notif.h / 2)],
             labels=[("wraps", wrap_x + 6, (deco.y + notif.y + notif.h) / 2 + 20)]),
        Edge(deco_kids, "t", deco, "b", "inherit"),
        Edge(manager, "b", strat, "t", "compose"),
        Edge(strat_kids, "t", strat, "b", "inherit"),
        Edge(manager, "l", room, "r", "depend", labels=[("«use»", room.x + room.w + 40, room.y + room.h / 2 - 6)]),
    ] + tree_edges([channels, deco], notif, "realize", bus_gap=26)
    return class_diagram([campus, web, demo, instructor, course, student, room, manager, subject, observer_if,
                          factory_box, notif, strat, channels, deco, deco_kids, strat_kids], edges)

def schedule_sequence():
    seq = Sequence(["Browser", "WebServer", "Course", "Student", "NotificationFactory",
                    "Important", "Timestamp", "Email/SMS/InApp"], gap=26)
    seq.activate("Browser")
    seq.call("Browser", "WebServer", "POST /api/schedule")
    seq.call("WebServer", "Course", "setSchedule(newSchedule)")
    seq.self_call("Course", "notifyObservers()")
    seq.frame_start("loop", "[for each registered observer]", "Course", "Email/SMS/InApp")
    seq.call("Course", "Student", "update(code, title, schedule)")
    seq.call("Student", "NotificationFactory", "createNotification(preference)")
    seq.reply("NotificationFactory", "Student", "unique_ptr<Notification>")
    seq.self_call("Student", "wrap: Important(Timestamp(channel))")
    seq.call("Student", "Important", "send(contact, msg)")
    seq.call("Important", "Timestamp", "send(\u2026, \"[IMPORTANT] \" + msg)")
    seq.call("Timestamp", "Email/SMS/InApp", "send(\u2026, msg + \"Sent at \u2026\")")
    seq.reply("Email/SMS/InApp", "Timestamp", "Delivery")
    seq.reply("Timestamp", "Important", "Delivery")
    seq.reply("Important", "Student", "Delivery")
    seq.self_call("Student", "inbox_.push_back(delivery)")
    seq.reply("Student", "Course")
    seq.frame_end()
    seq.reply("Course", "WebServer", "true")
    seq.reply("WebServer", "Browser", "JSON { event, state }")
    seq.end("Browser")
    return seq.svg()


def booking_sequence():
    seq = Sequence(["Browser", "WebServer", "BookingManager", "BookingStrategy (chosen)"], gap=110)
    seq.activate("Browser")
    seq.call("Browser", "WebServer", "POST /api/book")
    seq.self_call("WebServer", "strategyFor(key): unique_ptr<BookingStrategy>")
    seq.call("WebServer", "BookingManager", "setStrategy(move(strategy))")
    seq.reply("BookingManager", "WebServer")
    seq.call("WebServer", "BookingManager", "bookClassroom(room, attendees, days, slot)")
    seq.frame_start("alt", "[room already reserved for this slot]", "BookingManager", "BookingStrategy (chosen)")
    seq.self_call("BookingManager", "result = rejected (duplicate)")
    seq.frame_else("[slot is free]")
    seq.call("BookingManager", "BookingStrategy (chosen)", "book(room, attendees, days)")
    seq.self_call("BookingStrategy (chosen)", "check its own days window")
    seq.self_call("BookingStrategy (chosen)", "checkCapacity(room, attendees)")
    seq.reply("BookingStrategy (chosen)", "BookingManager", "BookingDecision")
    seq.self_call("BookingManager", "if approved: reservations_.push_back()")
    seq.frame_end()
    seq.reply("BookingManager", "WebServer", "BookingResult")
    seq.reply("WebServer", "Browser", "JSON { event, state }")
    seq.end("Browser")
    return seq.svg()


def architecture():
    """Three layers: the browser UI, the C++ web layer, and the C++ domain with its patterns."""
    width = 980
    body = []

    def layer(y, h, title, subtitle, fill):
        body.append(f'<rect x="20" y="{y}" width="{width - 40}" height="{h}" fill="{fill}" stroke="{INK}" stroke-width="1.3"/>')
        body.append(svg_text(36, y + 24, title, 15, bold=True))
        body.append(svg_text(36, y + 43, subtitle, 12.5, color=GREY_DARK))

    def module(x, y, w, h, name, lines, highlight=False):
        body.append(f'<rect x="{x}" y="{y}" width="{w}" height="{h}" fill="{RED_TINT if highlight else "#ffffff"}" '
                    f'stroke="{INK}" stroke-width="1.2"/>')
        body.append(svg_text(x + w / 2, y + 20, name, 13.5, bold=True, anchor="middle"))
        for i, line in enumerate(lines):
            body.append(svg_text(x + w / 2, y + 40 + i * 17, line, 12, color=GREY_DARK, anchor="middle"))

    def arrow(x, y1, y2, label):
        body.append(f'<line x1="{x}" y1="{y1}" x2="{x}" y2="{y2}" stroke="{INK}" stroke-width="1.4"/>')
        body.append(f'<polygon points="{x},{y2} {x - 6},{y2 - 11} {x + 6},{y2 - 11}" fill="{INK}"/>')
        body.append(svg_text(x + 10, (y1 + y2) / 2 + 4, label, 12, color=GREY_DARK))

    layer(20, 100, "Presentation (browser)", "web/index.html, styles.css, app.js: renders state, sends forms", GREY_LIGHT)
    module(620, 40, 300, 62, "Week · Courses · Students", ["tabs rendered from JSON"])
    arrow(770, 120, 172, "HTTP: form fields in, JSON out")
    layer(172, 100, "Web layer (C++)", "WebServer.cpp on cpp-httplib, JsonWriter; one mutex guards the campus", GREY_LIGHT)
    module(560, 192, 360, 62, "runWebServer(campus)", ["/api/state, /schedule, /enroll, /unenroll, /book …"])
    arrow(770, 272, 324, "method calls")
    layer(324, 270, "Domain (C++)", "Campus owns every object; the four patterns live here", GREY_LIGHT)
    module(380, 372, 180, 34, "Campus", [], highlight=True)
    cols = [("Observer", ["Course → Student", "register / remove /", "notifyObservers"]),
            ("Simple Factory", ["NotificationFactory", "Email / SMS / InApp"]),
            ("Decorator", ["Important(Timestamp(", "channel))"]),
            ("Strategy", ["BookingManager", "Regular / Instructor /", "SpecialEvent"])]
    x = 44
    for name, lines in cols:
        module(x, 440, 215, 84, name, lines, highlight=True)
        body.append(f'<line x1="470" y1="406" x2="470" y2="424" stroke="{INK}" stroke-width="1.2"/>')
        body.append(f'<polyline points="470,424 {x + 107},424 {x + 107},440" fill="none" stroke="{INK}" stroke-width="1.2"/>')
        x += 230
    body.append(svg_text(width - 36, 578, "ConsoleDemo (--demo) calls the same domain classes directly", 12, italic=True,
                         color=GREY_DARK, anchor="end"))
    return svg_document(width, 614, body)


DIAGRAMS = {
    "uml-observer": observer,
    "uml-factory": factory,
    "uml-decorator": decorator,
    "uml-strategy": strategy,
    "uml-class-full": full_class,
    "uml-seq-schedule": schedule_sequence,
    "uml-seq-booking": booking_sequence,
    "architecture": architecture,
}


def find_chrome():
    for candidate in CHROME_CANDIDATES:
        if candidate and Path(candidate).exists():
            return candidate
    sys.exit("No Chrome or Edge found; set CHROME to its path.")


def render(name, svg, chrome):
    svg_path = HERE / f"{name}.svg"
    svg_path.write_text(svg, encoding="utf-8")
    width = int(svg.split('width="')[1].split('"')[0])
    height = int(svg.split('height="')[1].split('"')[0])
    png_path = FIGURES / f"{name}.png"
    subprocess.run([chrome, "--headless=new", "--disable-gpu", "--hide-scrollbars",
                    f"--screenshot={png_path}", f"--window-size={width},{height}",
                    "--force-device-scale-factor=2", svg_path.resolve().as_uri()],
                   check=True, capture_output=True)
    print(f"{png_path.name}: {width}x{height}")


def place_side_by_side(left_name, right_name, out_name, gap=60):
    """The report shows both sequence diagrams in one figure to stay within its page limit."""
    from PIL import Image
    left = Image.open(FIGURES / f"{left_name}.png")
    right = Image.open(FIGURES / f"{right_name}.png")
    combined = Image.new("RGB", (left.width + right.width + gap, max(left.height, right.height)), "white")
    combined.paste(left, (0, 0))
    combined.paste(right, (left.width + gap, 0))
    combined.save(FIGURES / f"{out_name}.png")
    (FIGURES / f"{left_name}.png").unlink()
    (FIGURES / f"{right_name}.png").unlink()
    print(f"{out_name}.png: {left_name} + {right_name}")


if __name__ == "__main__":
    FIGURES.mkdir(exist_ok=True)
    chrome = find_chrome()
    for diagram_name, build in DIAGRAMS.items():
        render(diagram_name, build(), chrome)
    place_side_by_side("uml-seq-schedule", "uml-seq-booking", "uml-sequences")
