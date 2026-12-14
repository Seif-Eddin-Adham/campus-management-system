// Campus Management System UI.
// Every rule lives in the C++ program; this file only calls its JSON API
// (see WebServer.cpp) and draws the answers.

const DAYS = ["Sun", "Mon", "Tue", "Wed", "Thu"];
const DAY_NAMES = { Sun: "Sunday", Mon: "Monday", Tue: "Tuesday", Wed: "Wednesday", Thu: "Thursday" };
const HOURS = ["08:00", "09:00", "10:00", "11:00", "12:00", "13:00", "14:00", "15:00", "16:00"];

const STRATEGY_RULES = {
  regular: "Students book 1 to 14 days ahead.",
  instructor: "Instructors book 0 to 60 days ahead.",
  event: "Special events book 7 to 90 days ahead.",
};

const CHANNEL_LABEL = { email: "Email", sms: "SMS", inapp: "In-App" };

const ICONS = {
  Email: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="3" y="5" width="18" height="14" rx="1.5"/><path d="m3.5 6 8.5 7 8.5-7"/></svg>',
  SMS: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><rect x="6" y="2.5" width="12" height="19" rx="2"/><path d="M10.5 18.5h3"/></svg>',
  "In-App": '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><path d="M6 16V11a6 6 0 0 1 12 0v5l1.5 2h-15Z"/><path d="M10 20.5a2 2 0 0 0 4 0"/></svg>',
  ok: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="m8 12.5 2.8 2.8L16.5 9"/></svg>',
  bad: '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="m9 9 6 6m0-6-6 6"/></svg>',
};

const ui = {
  state: null,
  tab: "week",
  selectedCourse: "CS301",
  selectedStudent: null,
  lastSchedule: null, // the schedule event of the latest change
  lastBooking: null,  // the booking event of the latest request
  freshChange: false, // animate the next timetable draw
};

const $ = (id) => document.getElementById(id);

function escapeHtml(text) {
  return String(text).replace(/[&<>"']/g, (c) => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" })[c]);
}

function channelTag(channel) {
  return `<span class="channel">${ICONS[channel] || ""}${escapeHtml(channel)}</span>`;
}

function parseSlot(text) {
  const match = /^(Sun|Mon|Tue|Wed|Thu) (\d\d:00)$/.exec(text || "");
  if (!match || !HOURS.includes(match[2])) return null;
  return { day: match[1], hour: match[2] };
}

function findCourse(code) {
  return ui.state.courses.find((c) => c.code === code);
}

function findStudent(id) {
  return ui.state.students.find((s) => s.id === id);
}

// ---------- talking to the C++ server ----------

async function api(path, fields) {
  const options = fields
    ? { method: "POST", body: new URLSearchParams(fields) }
    : { method: "GET" };

  let response;
  try {
    response = await fetch(path, options);
  } catch {
    $("offline").hidden = false;
    throw new Error("offline");
  }

  $("offline").hidden = true;
  const answer = await response.json();
  ui.state = answer.state;
  return answer;
}

// Disables a form's submit button while the request runs.
async function busy(form, label, work) {
  const button = form.querySelector("[type=submit]");
  const original = button.textContent;
  button.disabled = true;
  button.textContent = label;
  try {
    return await work();
  } finally {
    button.disabled = false;
    button.textContent = original;
  }
}

// ---------- tabs ----------

function showTab(name, focus) {
  ui.tab = name;
  for (const tab of document.querySelectorAll('[role="tab"]')) {
    const selected = tab.id === `tab-${name}`;
    tab.setAttribute("aria-selected", String(selected));
    tab.tabIndex = selected ? 0 : -1;
    $(tab.getAttribute("aria-controls")).hidden = !selected;
    if (selected && focus) tab.focus();
  }
  render();
}

function wireTabs() {
  const tabs = [...document.querySelectorAll('[role="tab"]')];
  tabs.forEach((tab, index) => {
    tab.addEventListener("click", () => showTab(tab.id.replace("tab-", "")));
    tab.addEventListener("keydown", (event) => {
      const step = { ArrowRight: 1, ArrowLeft: -1 }[event.key];
      if (!step) return;
      const next = tabs[(index + step + tabs.length) % tabs.length];
      showTab(next.id.replace("tab-", ""), true);
    });
  });
}

// ---------- week view ----------

function renderTimetable() {
  const cells = {};
  const offGrid = [];
  const changed = ui.lastSchedule;

  const put = (slot, html) => {
    const key = `${slot.day} ${slot.hour}`;
    (cells[key] ||= []).push(html);
  };

  for (const course of ui.state.courses) {
    const slot = parseSlot(course.schedule);
    if (!slot) {
      offGrid.push(`${course.code} (${course.schedule})`);
      continue;
    }
    const isChanged = changed && changed.course === course.code && changed.to === course.schedule;
    const classes = ["block"];
    if (isChanged) classes.push("block-changed");
    if (isChanged && ui.freshChange) classes.push("block-new");
    if (course.code === ui.selectedCourse) classes.push("is-selected");
    put(slot, `<button type="button" class="${classes.join(" ")}" data-course="${escapeHtml(course.code)}"
      aria-label="${escapeHtml(course.code)} ${escapeHtml(course.title)}, ${escapeHtml(course.schedule)}">
      <b>${escapeHtml(course.code)}</b><small>${escapeHtml(course.title)}</small></button>`);
  }

  // The registrar's correction: the old slot stays visible, struck through.
  if (changed) {
    const course = findCourse(changed.course);
    const was = parseSlot(changed.from);
    if (course && was && course.schedule === changed.to) {
      const classes = ["block", "block-was"];
      if (ui.freshChange) classes.push("block-new");
      put(was, `<div class="${classes.join(" ")}" aria-label="${escapeHtml(course.code)} moved from here to ${escapeHtml(changed.to)}">
        <b>${escapeHtml(course.code)}</b><small>moved to ${escapeHtml(changed.to)}</small></div>`);
    }
  }

  for (const booking of ui.state.reservations) {
    const slot = parseSlot(booking.timeSlot);
    if (!slot) continue;
    put(slot, `<div class="block block-booking" aria-label="Room ${escapeHtml(booking.room)} booked, ${escapeHtml(booking.timeSlot)}">
      <b>${escapeHtml(booking.room)}</b><small>${escapeHtml(booking.strategy)} · ${booking.attendees}&nbsp;people</small></div>`);
  }

  let html = `<div class="tt-corner"></div>`;
  html += DAYS.map((d) => `<div class="tt-day" title="${DAY_NAMES[d]}">${d}</div>`).join("");
  for (const hour of HOURS) {
    html += `<div class="tt-hour">${hour}</div>`;
    for (const day of DAYS) {
      html += `<div class="tt-cell">${(cells[`${day} ${hour}`] || []).join("")}</div>`;
    }
  }
  $("timetable").innerHTML = html;

  const note = $("offgrid");
  note.hidden = offGrid.length === 0;
  note.textContent = offGrid.length ? `Outside Sunday–Thursday 08:00–16:00: ${offGrid.join(", ")}` : "";

  ui.freshChange = false;
}

function fillSelect(select, items, selected) {
  select.innerHTML = items
    .map(([value, label]) => `<option value="${escapeHtml(value)}"${value === selected ? " selected" : ""}>${escapeHtml(label)}</option>`)
    .join("");
}

function renderScheduleForm() {
  const course = findCourse(ui.selectedCourse) || ui.state.courses[0];
  ui.selectedCourse = course.code;

  fillSelect($("schedule-course"), ui.state.courses.map((c) => [c.code, `${c.code} · ${c.title}`]), course.code);

  const slot = parseSlot(course.schedule) || { day: "Sun", hour: "10:00" };
  if (document.activeElement !== $("schedule-day")) fillSelect($("schedule-day"), DAYS.map((d) => [d, DAY_NAMES[d]]), slot.day);
  if (document.activeElement !== $("schedule-time")) fillSelect($("schedule-time"), HOURS.map((h) => [h, h]), slot.hour);

  const event = ui.lastSchedule && ui.lastSchedule.course === course.code ? ui.lastSchedule : null;
  $("schedule-current").innerHTML = event
    ? `Meets <s>${escapeHtml(event.from)}</s> <strong>${escapeHtml(course.schedule)}</strong>`
    : `Meets <strong>${escapeHtml(course.schedule)}</strong> · ${course.students.length} of ${course.capacity} seats taken`;

  renderObservers(course, event);
}

function renderObservers(course, event) {
  const box = $("observers");

  if (event) {
    const n = event.deliveries.length;
    box.innerHTML = n
      ? `<h3>${n} ${n === 1 ? "student" : "students"} notified</h3>
         <ul class="people fresh">${event.deliveries.map((d) => `
           <li><span class="who">${escapeHtml(d.name)}</span>${channelTag(d.channel)}
           <span class="addr">Sent to ${escapeHtml(d.recipient)}</span></li>`).join("")}</ul>
         <p class="why">Every enrolled student observes ${escapeHtml(course.code)}. The notification factory built each message for the channel that student prefers, and decorators marked it important and timestamped it.</p>`
      : `<h3>Nobody was notified</h3><p class="why">${escapeHtml(course.code)} has no enrolled students, so it has no observers. Enroll someone on the Courses tab.</p>`;
    box.querySelector(".people")?.addEventListener("animationend", (e) => e.currentTarget.classList.remove("fresh"), { once: true });
    return;
  }

  const students = course.students.map(findStudent).filter(Boolean);
  box.innerHTML = students.length
    ? `<h3>Will be notified (${students.length})</h3>
       <ul class="people">${students.map((s) => `
         <li><span class="who">${escapeHtml(s.name)}</span>${channelTag(CHANNEL_LABEL[s.preference])}</li>`).join("")}</ul>`
    : `<h3>No one enrolled</h3><p class="why">A schedule change here notifies nobody. Enroll students on the Courses tab.</p>`;
}

function renderBookingForm() {
  const strategy = document.querySelector('input[name="strategy"]:checked').value;
  $("strategy-rule").textContent = STRATEGY_RULES[strategy];

  const room = $("booking-room").value || "B-204";
  fillSelect($("booking-room"), ui.state.classrooms.map((r) => [r.room, `${r.room} · ${r.building} · ${r.capacity} seats`]), room);

  if (!$("booking-day").options.length) {
    fillSelect($("booking-day"), DAYS.map((d) => [d, DAY_NAMES[d]]), "Tue");
    fillSelect($("booking-time"), HOURS.map((h) => [h, h]), "10:00");
  }

  const verdict = $("verdict");
  const event = ui.lastBooking;
  if (!event) {
    verdict.className = "verdict hint";
    verdict.innerHTML = ui.state.reservations.length
      ? ""
      : "No rooms booked yet. Try B-204, 20 attendees, 5 days ahead, then book the same slot again.";
    return;
  }

  verdict.className = `verdict ${event.approved ? "ok" : "bad"}`;
  verdict.innerHTML = `
    <span class="verdict-head">${event.approved ? ICONS.ok : ICONS.bad}${event.approved ? "Approved" : "Rejected"} by the ${escapeHtml(event.strategy)} strategy</span>
    <span>${escapeHtml(event.reason)}</span>
    <span class="by">${escapeHtml(event.room)}, ${escapeHtml(event.timeSlot)} · ${event.attendees} attendees, ${event.days} days ahead</span>`;
}

// ---------- courses view ----------

function renderCourses() {
  $("course-rows").innerHTML = ui.state.courses.map((c) => {
    const full = c.students.length >= c.capacity;
    const moved = ui.lastSchedule && ui.lastSchedule.course === c.code && ui.lastSchedule.to === c.schedule;
    return `<tr tabindex="0" data-course="${escapeHtml(c.code)}" class="${c.code === ui.selectedCourse ? "is-selected" : ""}"
        aria-selected="${c.code === ui.selectedCourse}">
      <td class="code">${escapeHtml(c.code)}</td>
      <td>${escapeHtml(c.title)}</td>
      <td class="hide-sm">${escapeHtml(c.instructor || "Not assigned")}</td>
      <td>${moved ? `<s>${escapeHtml(ui.lastSchedule.from)}</s>` : ""}${escapeHtml(c.schedule)}</td>
      <td class="num${full ? " full" : ""}">${c.students.length} / ${c.capacity}${full ? " full" : ""}</td>
    </tr>`;
  }).join("");

  const course = findCourse(ui.selectedCourse) || ui.state.courses[0];
  const enrolled = course.students.map(findStudent).filter(Boolean);
  const others = ui.state.students.filter((s) => !course.students.includes(s.id));

  $("course-detail").innerHTML = `
    <div class="detail-head">
      <h2>${escapeHtml(course.code)} · ${escapeHtml(course.title)}</h2>
      <p>${escapeHtml(course.instructor || "No instructor")} · meets ${escapeHtml(course.schedule)} · ${enrolled.length} of ${course.capacity} seats taken</p>
    </div>
    <h3>Enrolled students</h3>
    ${enrolled.length
      ? `<ul class="people">${enrolled.map((s) => `
          <li><span class="who">${escapeHtml(s.name)} <span class="empty">#${s.id}</span></span>
          <button type="button" class="btn btn-text" data-unenroll="${s.id}">Remove</button></li>`).join("")}</ul>`
      : `<p class="empty">Nobody is enrolled. Students who enroll start observing this course's schedule.</p>`}
    <form class="enroll-row" id="enroll-form">
      <label class="field"><span>Enroll a student</span>
        <select name="studentId" ${others.length ? "" : "disabled"}>
          ${others.length ? others.map((s) => `<option value="${s.id}">${escapeHtml(s.name)} (#${s.id})</option>`).join("") : "<option>Everyone is enrolled</option>"}
        </select>
      </label>
      <button class="btn btn-secondary" type="submit" ${others.length ? "" : "disabled"}>Enroll</button>
    </form>
    <p class="note" id="course-note" aria-live="polite"></p>`;
}

// ---------- students view ----------

function renderStudents() {
  if (!findStudent(ui.selectedStudent)) ui.selectedStudent = ui.state.students[0]?.id ?? null;

  $("student-rows").innerHTML = ui.state.students.map((s) => `
    <tr tabindex="0" data-student="${s.id}" class="${s.id === ui.selectedStudent ? "is-selected" : ""}" aria-selected="${s.id === ui.selectedStudent}">
      <td class="num">${s.id}</td>
      <td><span class="code">${escapeHtml(s.name)}</span></td>
      <td>
        <select data-preference="${s.id}" aria-label="Notify ${escapeHtml(s.name)} by">
          ${Object.entries(CHANNEL_LABEL).map(([key, label]) => `<option value="${key}"${key === s.preference ? " selected" : ""}>${label}</option>`).join("")}
        </select>
      </td>
      <td class="hide-sm">${s.courses.length ? s.courses.map(escapeHtml).join(", ") : '<span class="empty">None</span>'}</td>
      <td class="num">${s.inbox.length}</td>
    </tr>`).join("");

  const student = findStudent(ui.selectedStudent);
  if (!student) {
    $("student-detail").innerHTML = `<p class="empty">No students yet. Add one with the form on the left.</p>`;
    return;
  }

  const inbox = [...student.inbox].reverse();
  $("student-detail").innerHTML = `
    <div class="detail-head">
      <h2>${escapeHtml(student.name)}</h2>
      <p>#${student.id} · ${escapeHtml(student.email)} · notified by ${CHANNEL_LABEL[student.preference]}</p>
    </div>
    <h3>Inbox (${inbox.length})</h3>
    ${inbox.length
      ? `<ul class="inbox">${inbox.map((d) => `
          <li><span class="meta">${channelTag(d.channel)} to ${escapeHtml(d.recipient)}</span>
          <span class="msg">${escapeHtml(d.message)}</span></li>`).join("")}</ul>`
      : `<p class="empty">Nothing yet. ${student.courses.length
          ? `Change the schedule of ${escapeHtml(student.courses[0])} on the Week tab and a notification lands here.`
          : "Enroll this student in a course, then change that course's schedule."}</p>`}`;
}

// ---------- render ----------

function render() {
  if (!ui.state) return;
  if (ui.tab === "week") {
    renderTimetable();
    renderScheduleForm();
    renderBookingForm();
  } else if (ui.tab === "courses") {
    renderCourses();
  } else {
    renderStudents();
  }
}

// ---------- actions ----------

function wireActions() {
  $("timetable").addEventListener("click", (event) => {
    const block = event.target.closest("[data-course]");
    if (!block) return;
    ui.selectedCourse = block.dataset.course;
    render();
    $("schedule-day").focus();
  });

  $("schedule-course").addEventListener("change", (event) => {
    ui.selectedCourse = event.target.value;
    render();
  });

  $("schedule-form").addEventListener("submit", async (event) => {
    event.preventDefault();
    const form = event.currentTarget;
    const error = $("schedule-error");
    const schedule = `${$("schedule-day").value} ${$("schedule-time").value}`;
    const answer = await busy(form, "Changing…", () => api("/api/schedule", { courseCode: ui.selectedCourse, schedule }));
    error.hidden = answer.ok;
    error.textContent = answer.ok ? "" : answer.message;
    if (answer.event) {
      ui.lastSchedule = answer.event;
      ui.freshChange = true;
    }
    render();
  });

  for (const radio of document.querySelectorAll('input[name="strategy"]')) {
    radio.addEventListener("change", () => {
      $("strategy-rule").textContent = STRATEGY_RULES[radio.value];
    });
  }

  $("booking-form").addEventListener("submit", async (event) => {
    event.preventDefault();
    const form = event.currentTarget;
    const answer = await busy(form, "Checking the rules…", () => api("/api/book", {
      strategy: form.elements.strategy.value,
      room: $("booking-room").value,
      timeSlot: `${$("booking-day").value} ${$("booking-time").value}`,
      attendees: $("booking-attendees").value,
      days: $("booking-days").value,
    }));
    ui.lastBooking = answer.event || {
      approved: false, strategy: "booking", reason: answer.message,
      room: $("booking-room").value, timeSlot: `${$("booking-day").value} ${$("booking-time").value}`,
      attendees: $("booking-attendees").value || 0, days: $("booking-days").value || 0,
    };
    render();
  });

  $("reset").addEventListener("click", async () => {
    await api("/api/reset", {});
    Object.assign(ui, { selectedCourse: "CS301", selectedStudent: null, lastSchedule: null, lastBooking: null });
    render();
  });

  // Courses tab
  $("course-rows").addEventListener("click", (event) => {
    const row = event.target.closest("[data-course]");
    if (!row) return;
    ui.selectedCourse = row.dataset.course;
    render();
  });

  $("course-detail").addEventListener("click", async (event) => {
    const button = event.target.closest("[data-unenroll]");
    if (!button) return;
    button.disabled = true;
    const answer = await api("/api/unenroll", { studentId: button.dataset.unenroll, courseCode: ui.selectedCourse });
    render();
    showNote("course-note", answer);
  });

  $("course-detail").addEventListener("submit", async (event) => {
    event.preventDefault();
    const form = event.target;
    const answer = await busy(form, "Enrolling…", () => api("/api/enroll", { studentId: form.elements.studentId.value, courseCode: ui.selectedCourse }));
    render();
    showNote("course-note", answer);
  });

  // Students tab
  $("student-rows").addEventListener("click", (event) => {
    if (event.target.closest("select")) return;
    const row = event.target.closest("[data-student]");
    if (!row) return;
    ui.selectedStudent = Number(row.dataset.student);
    render();
  });

  $("student-rows").addEventListener("change", async (event) => {
    const select = event.target.closest("[data-preference]");
    if (!select) return;
    await api("/api/students/preference", { studentId: select.dataset.preference, preference: select.value });
    render();
  });

  $("add-student").addEventListener("submit", async (event) => {
    event.preventDefault();
    const form = event.currentTarget;
    const answer = await busy(form, "Adding…", () => api("/api/students", {
      name: form.elements.name.value.trim(), email: form.elements.email.value.trim(), preference: form.elements.preference.value,
    }));
    if (answer.ok) {
      ui.selectedStudent = ui.state.students[ui.state.students.length - 1].id;
      form.reset();
    }
    render();
    showNote("add-student-note", answer);
  });

  // Enter and Space select a focused table row.
  for (const id of ["course-rows", "student-rows"]) {
    $(id).addEventListener("keydown", (event) => {
      if ((event.key === "Enter" || event.key === " ") && event.target.matches("tr")) {
        event.preventDefault();
        const key = event.target.dataset.course || event.target.dataset.student;
        event.target.click();
        // The click re-renders the table, so focus the new row with the same key.
        $(id).querySelector(`[data-course="${key}"], [data-student="${key}"]`)?.focus();
      }
    });
  }
}

function showNote(id, answer) {
  const note = $(id);
  if (!note) return;
  note.textContent = answer.message;
  note.classList.toggle("bad", !answer.ok);
}

// ---------- start ----------

wireTabs();
wireActions();
api("/api/state").then(render).catch(() => {});
