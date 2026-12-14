"""Captures the report's web-interface screenshots from the running program.

Start the program first (campus.exe --no-browser), then run:  python capture_screenshots.py
Needs Playwright for Python and Chrome (or set CHROME to a Chromium-based browser).
The sample data is reset before and after, so the shots are always the same.
"""

import os
from pathlib import Path

from PIL import Image
from playwright.sync_api import sync_playwright

FIGURES = Path(__file__).parent.parent / "figures"
URL = "http://localhost:8080/"
CHROME = os.environ.get("CHROME", os.path.expandvars(r"%LOCALAPPDATA%\Google\Chrome\Application\chrome.exe"))


def change_schedule(page):
    page.select_option("#schedule-course", "CS301")
    page.select_option("#schedule-day", "Mon")
    page.select_option("#schedule-time", "12:00")
    page.click("#schedule-form button[type=submit]")
    page.wait_for_timeout(900)


def request_rejected_booking(page):
    page.check('input[name="strategy"][value="event"]', force=True)
    page.select_option("#booking-room", "Hall 2")
    page.select_option("#booking-day", "Thu")
    page.select_option("#booking-time", "14:00")
    page.fill("#booking-attendees", "120")
    page.fill("#booking-days", "3")
    page.click("#booking-form button[type=submit]")
    page.wait_for_timeout(1500)


def capture_week(browser):
    page = browser.new_page(viewport={"width": 1440, "height": 1640}, device_scale_factor=2)
    page.goto(URL)
    page.click("#reset")
    page.wait_for_timeout(600)
    change_schedule(page)
    request_rejected_booking(page)
    page.screenshot(path=str(FIGURES / "ui-week.png"), clip={"x": 0, "y": 0, "width": 1440, "height": 1270})
    page.close()


def capture_courses_and_students(browser):
    page = browser.new_page(viewport={"width": 1440, "height": 900}, device_scale_factor=2)
    page.goto(URL)
    page.click("#reset")
    page.wait_for_timeout(500)
    change_schedule(page)
    clip = {"x": 0, "y": 0, "width": 1440, "height": 700}
    page.click("#tab-courses")
    page.click('#course-rows tr[data-course="CS301"]')
    page.wait_for_timeout(400)
    courses = FIGURES / "ui-courses.png"
    page.screenshot(path=str(courses), clip=clip)
    page.click("#tab-students")
    page.click('#student-rows tr[data-student="1001"]')
    page.wait_for_timeout(400)
    students = FIGURES / "ui-students.png"
    page.screenshot(path=str(students), clip=clip)
    page.click("#reset")
    page.close()

    left, right = Image.open(courses), Image.open(students)
    combined = Image.new("RGB", (left.width + right.width + 40, left.height), "white")
    combined.paste(left, (0, 0))
    combined.paste(right, (left.width + 40, 0))
    combined.thumbnail((3000, 3000))
    combined.save(FIGURES / "ui-courses-students.png")
    courses.unlink()
    students.unlink()


if __name__ == "__main__":
    with sync_playwright() as playwright:
        browser = playwright.chromium.launch(executable_path=CHROME)
        capture_week(browser)
        capture_courses_and_students(browser)
        browser.close()
    print("Screenshots written to", FIGURES)
