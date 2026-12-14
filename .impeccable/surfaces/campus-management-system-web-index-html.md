---
version: 1
slug: "campus-management-system-web-index-html"
primary_target: "campus management system/web/index.html"
related_targets: []
---

Scope: the whole web UI served by the C++ program (campus management system/web/index.html). Visitor mode: Operate.
Audience/job: a team member drives the app live for the TA and doctor; each design pattern must be visible the moment it acts. Constraints: the C++ code owns every rule; the page only calls the JSON API and renders results. Projected in a classroom: large type, strong contrast.
Memorable moment: changing a course's schedule strikes the old block on the week grid, sets the new one, and lists every enrolled student who was notified with the channel the factory produced.
Unresolved: none.

## Direction contract

THESIS: The campus as its term timetable. Course meetings and room bookings are set in the week grid's column rhythm; every change is a registrar's correction, struck and reset, never a silent overwrite. Refuses the stat-card admin dashboard with a sidebar.

OWN-WORLD: Registrar navy (#14213d) header and ink; white sheet ruled in cool grey (#e1e5ee) on a blue-grey ground (#e9ecf2); correction vermilion (#e4572e) for changes and primary actions; register teal (#2a9d8f) for room bookings; Barlow throughout with tabular figures; square-cornered blocks, hairline rules, no cards-in-cards.

STORY: The examiner sees the week at a glance, watches a schedule change fan out to its enrolled students (Observer), sees each student's notification stamped Email, SMS or In-App (Factory), and sees each booking approved or refused by a named rulebook with its reason (Strategy).

FIRST VIEWPORT: Navy bar with product name and Week / Courses / Students tabs plus Reset demo data. Left, about 70% width: the Sun–Thu, 08:00–17:00 timetable grid, course blocks in navy, bookings in teal, the latest correction in vermilion with its struck predecessor. Right dock: the selected course's schedule change form and its "Notified" list, then the Book a room form with strategy select and the latest verdict.

FORM: Registrar's timetable, grounded candidate 1 of 7 (chosen as IMPECCABLE’S PICK). seed:5959ebe12c5806d3

FINISH: unreviewed and undocumented is unfinished; this build ends with the finish review, the verdict, DESIGN.md, and every shipping raster carrying its provenance
