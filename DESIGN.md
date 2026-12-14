---
name: Campus Management System
description: A registrar's week timetable where every schedule change is struck and reset in plain sight.
colors:
  registrar-navy: "#14213d"
  navy-raised: "#22325a"
  ink-muted: "#4a5672"
  ink-faint: "#6b7590"
  blue-grey-ground: "#e9ecf2"
  sheet-white: "#ffffff"
  rule: "#d5dbe6"
  rule-soft: "#e8ebf1"
  head-tint: "#f4f6fa"
  field-stroke: "#b4bdd0"
  correction: "#c8431f"
  correction-deep: "#a9361a"
  correction-tint: "#fbe9e3"
  tab-underline: "#e4572e"
  register-teal: "#1f7a70"
  register-tint: "#e1f1ee"
  refusal: "#b42318"
  refusal-tint: "#fdecea"
typography:
  headline:
    fontFamily: "Barlow, Segoe UI, sans-serif"
    fontSize: "22px"
    fontWeight: 700
    lineHeight: 1.15
  title:
    fontFamily: "Barlow, Segoe UI, sans-serif"
    fontSize: "19px"
    fontWeight: 700
    lineHeight: 1.15
  subtitle:
    fontFamily: "Barlow, Segoe UI, sans-serif"
    fontSize: "17px"
    fontWeight: 700
    lineHeight: 1.15
  body:
    fontFamily: "Barlow, Segoe UI, sans-serif"
    fontSize: "17px"
    fontWeight: 500
    lineHeight: 1.4
    fontFeature: "tnum"
  label:
    fontFamily: "Barlow, Segoe UI, sans-serif"
    fontSize: "16px"
    fontWeight: 600
    lineHeight: 1.4
  caption:
    fontFamily: "Barlow, Segoe UI, sans-serif"
    fontSize: "15px"
    fontWeight: 500
    lineHeight: 1.4
  stamp:
    fontFamily: "Barlow, Segoe UI, sans-serif"
    fontSize: "15px"
    fontWeight: 700
    letterSpacing: "0.02em"
rounded:
  sm: "2px"
  md: "4px"
spacing:
  xs: "4px"
  sm: "8px"
  md: "12px"
  lg: "20px"
  xl: "28px"
components:
  button-primary:
    backgroundColor: "{colors.correction}"
    textColor: "{colors.sheet-white}"
    rounded: "{rounded.md}"
    padding: "0 18px"
    height: "44px"
  button-primary-hover:
    backgroundColor: "{colors.correction-deep}"
  button-secondary:
    backgroundColor: "{colors.registrar-navy}"
    textColor: "{colors.sheet-white}"
    rounded: "{rounded.md}"
    padding: "0 18px"
    height: "44px"
  button-secondary-hover:
    backgroundColor: "{colors.navy-raised}"
  button-ghost:
    textColor: "{colors.sheet-white}"
    rounded: "{rounded.md}"
    padding: "0 18px"
    height: "38px"
  button-text:
    textColor: "{colors.correction}"
    rounded: "{rounded.md}"
    padding: "0 10px"
    height: "32px"
  button-text-hover:
    backgroundColor: "{colors.correction-tint}"
    textColor: "{colors.correction}"
  input:
    backgroundColor: "{colors.sheet-white}"
    textColor: "{colors.registrar-navy}"
    rounded: "{rounded.md}"
    padding: "0 12px"
    height: "44px"
  block-course:
    backgroundColor: "{colors.registrar-navy}"
    textColor: "{colors.sheet-white}"
    rounded: "{rounded.sm}"
    padding: "6px 9px"
  block-course-hover:
    backgroundColor: "{colors.navy-raised}"
  block-booking:
    backgroundColor: "{colors.register-teal}"
    textColor: "{colors.sheet-white}"
    rounded: "{rounded.sm}"
    padding: "6px 9px"
  block-changed:
    backgroundColor: "{colors.correction}"
    textColor: "{colors.sheet-white}"
    rounded: "{rounded.sm}"
    padding: "6px 9px"
  block-was:
    textColor: "{colors.ink-faint}"
    rounded: "{rounded.sm}"
    padding: "6px 9px"
  channel-stamp:
    backgroundColor: "{colors.sheet-white}"
    textColor: "{colors.registrar-navy}"
    typography: "{typography.stamp}"
    rounded: "{rounded.sm}"
    padding: "2px 9px"
  segmented-selected:
    backgroundColor: "{colors.registrar-navy}"
    textColor: "{colors.sheet-white}"
    height: "44px"
  verdict-approved:
    backgroundColor: "{colors.register-tint}"
    textColor: "{colors.register-teal}"
    rounded: "{rounded.md}"
    padding: "12px 14px"
  verdict-refused:
    backgroundColor: "{colors.refusal-tint}"
    textColor: "{colors.refusal}"
    rounded: "{rounded.md}"
    padding: "12px 14px"
---

# Design System: Campus Management System

## Overview

**Creative North Star: "The Registrar's Correction Sheet"**

The campus is drawn as its term timetable. A white sheet, ruled in cool grey hairlines, sits on a blue-grey ground under a registrar-navy bar. Course meetings are set as navy blocks in the Sun–Thu, 08:00–17:00 grid's column rhythm; room bookings are set in register teal; and the one thing that just changed is set in correction vermilion beside its struck, dashed-outline predecessor. Nothing is silently overwritten: a correction is visible as a correction.

Density is that of a working register, not a dashboard. Type is large for projection (17px body, nothing in the working UI below 15px on desktop), contrast is strong, and every figure is tabular. Surfaces are flat sheets and panels side by side, never cards inside cards. The system refuses the stat-card admin dashboard with a sidebar: the timetable itself is the home view, and the right-hand dock holds the forms that act on it.

The contract named vermilion `#e4572e` and teal `#2a9d8f`. The build deliberately darkens both to the `correction` and `register-teal` tokens because white 15–17px text on the contract values fails 4.5:1. This is an accessibility adaptation, not drift: the contract vermilion survives only as the active-tab underline (`tab-underline`), a 4px bar that carries no text.

**Key Characteristics:**
- Navy for what is, teal for what is booked, vermilion for what just changed.
- Corrections are struck and reset, never overwritten.
- Flat white sheets on a blue-grey ground; hairline rules carry structure.
- Barlow throughout, tabular figures, projection-sized type.
- Square-cornered (2px blocks, 4px controls).

## Colors

A restrained registrar palette: one deep navy carries the structure and text, two saturated accents carry meaning, and everything else is cool grey.

### Primary
- **Correction Vermilion** (`correction`): the colour of change and of the action that causes it. Primary buttons ("Change schedule", "Book room"), the just-changed timetable block, the strike line through a moved block or old schedule, text-button links, the input caret, and "full" seat counts. Its hover is **Correction Deep** (`correction-deep`); its quiet backing is **Correction Tint** (`correction-tint`).
- **Contract Vermilion** (`tab-underline`): the brighter original vermilion, used only for the 4px underline under the selected tab in the navy bar. Never put text on it.

### Secondary
- **Register Teal** (`register-teal`): room bookings on the grid and the approved verdict. The same value doubles as the "ok" state colour. **Register Tint** (`register-tint`) backs the approved verdict.

### Tertiary
- **Refusal Red** (`refusal`): rejected bookings, field errors, the offline banner. **Refusal Tint** (`refusal-tint`) backs them. Refusal is distinct from correction: red says a rule refused, vermilion says a change happened.

### Neutral
- **Registrar Navy** (`registrar-navy`): top bar, course blocks, primary ink, selected segment, secondary buttons, and the focus ring.
- **Navy Raised** (`navy-raised`): hover on navy surfaces (blocks, secondary and ghost buttons).
- **Muted Ink** (`ink-muted`): field labels, legends, helper copy, table headers.
- **Faint Ink** (`ink-faint`): hour labels and struck predecessors.
- **Blue-Grey Ground** (`blue-grey-ground`): the page behind the sheets.
- **Sheet White** (`sheet-white`): sheets, panels, fields.
- **Rule** (`rule`) and **Soft Rule** (`rule-soft`): sheet borders and header rules; grid and list hairlines. The contract's single `#e1e5ee` landed as these two greys.
- **Head Tint** (`head-tint`): day headers, table headers, hover on segments, the neutral hint verdict.
- **Field Stroke** (`field-stroke`): input, select and segmented-control borders.

### Named Rules
**The Three Meanings Rule.** On the grid, navy means a scheduled meeting, teal means a room booking, vermilion means the latest correction. No fourth block colour; no accent used decoratively.

**The Text-Bearing Vermilion Rule.** Any vermilion that carries text uses `correction`, never the contract `#e4572e`. White on `#e4572e` fails 4.5:1; it is reserved for the text-free tab underline.

## Typography

**Display Font:** none; the system has no display tier.
**Body Font:** Barlow (self-hosted, 400/500/600/700), with Segoe UI and sans-serif fallback.

**Character:** One grotesque in four weights, set with tabular figures so times, IDs and seat counts align like a printed register. Weight, not size, does most of the hierarchy work.

### Hierarchy
- **Headline** (700, 22px, 1.15): sheet titles ("Week timetable", "Courses", "Students").
- **Title** (700, 19px, 1.15): dock panel titles ("Change a course's schedule", "Book a room"). The brand in the bar is 700 at 20px.
- **Subtitle** (700, 17px, 1.15): sub-heads inside panels ("Will be notified (4)").
- **Body** (500, 17px, 1.4, tabular): everything by default. Drops to 16px under 760px.
- **Label** (600, 16px): field labels, hour labels, legends, helper and secondary copy, the block's second line.
- **Caption** (500–700, 15px): block text, table headers (700), notes and errors (600).
- **Stamp** (700, 15px, 0.02em, uppercase): only the notification channel stamp (EMAIL / SMS / IN-APP).

### Named Rules
**The Projection Floor Rule.** Working text stays at 15px or larger on desktop. Hierarchy comes from weight (500 / 600 / 700) before size.

**The Tabular Rule.** `font-variant-numeric: tabular-nums` is set on the body and never turned off.

## Layout

A sticky 60px navy bar, then a two-column working area on the blue-grey ground: a fluid sheet on the left and a fixed dock on the right (400px beside the week grid, 420px beside the Courses and Students tables), separated by a 20px gap with 28px page padding. The dock is sticky beneath the bar, scrolls internally, and fades its last 28px out with a mask.

The week grid is a 76px hour column plus five equal day columns; rows divide the viewport height below the bar into nine hours (minimum 58px), so the whole day fits one screen. Day headers stick under the bar.

Spacing rhythm: 4px inside cells, 8–12px between controls, 16–20px inside sheet heads and panels, 20px between regions, 28px at the page edge.

Responsive: under 1180px the dock stacks below the sheet and stops being sticky. Under 760px the bar wraps with tabs on their own 48px row, page padding drops to 12px, the legend hides, the hour column narrows to 52px, block second lines hide, and three-field rows stack.

## Elevation & Depth

Flat. There are no drop shadows. Depth is conveyed by the ground/sheet contrast (white on `blue-grey-ground`), 1px rules, and tinted header rows. The only `box-shadow` in the system is a selection ring.

### Shadow Vocabulary
- **Selection ring** (`box-shadow: 0 0 0 3px #fff, 0 0 0 5px <block colour>`): marks the selected timetable block, a white gap then a 2px ring in the block's own colour (navy, or `correction` for a changed block).

### Named Rules
**The Flat Sheet Rule.** Sheets and panels sit flat on the ground with a 1px `rule` border. Never add a shadow to lift a surface, and never nest a bordered panel inside another.

## Shapes

Square-cornered. Timetable blocks, legend keys and channel stamps use 2px (`rounded.sm`); buttons, fields, segmented ends and verdicts use 4px (`rounded.md`); sheets and panels are fully square. Borders are 1px hairlines, except the 1.5px dashed outline of a struck predecessor block and the 1.5px solid outline of a channel stamp. Strike-throughs are 2px vermilion lines.

## Components

### Buttons
Confident, flat, solid-filled, 700 weight.
- **Shape:** gently squared (4px), minimum 44px tall, 18px side padding.
- **Primary:** vermilion fill (`correction`), white text; the button that makes a change or a booking.
- **Secondary:** navy fill, white text; additive actions ("Add student", "Enroll").
- **Ghost:** transparent on the navy bar with a `#4c5c82` hairline, 38px tall ("Reset sample data"); hover fills `navy-raised`.
- **Text:** vermilion text, 32px tall, tinted `correction-tint` on hover ("Remove").
- **Hover / Focus:** 150ms colour transitions; focus is a 3px navy outline with 2px offset (white on the navy bar). Disabled shows a progress cursor.

### Chips: Channel Stamp
- **Style:** white with a 1.5px navy outline, 2px corners, uppercase 15px/700 label, preceded by a 16px stroked line icon (envelope, phone, bell).
- **Role:** stamps which factory product delivered each notification. Not interactive.

### Cards / Containers
- **Sheet:** white, 1px `rule` border, square corners; head row 16px × 20px with a rule beneath.
- **Panel:** same material, 18px × 20px padding, 12px internal gap. Panels stack in the dock with a 20px gap.
- **Shadow Strategy:** none (see Elevation & Depth).

### Inputs / Fields
- **Style:** white, 1px `field-stroke` border, 4px corners, 44px tall, 12px side padding, vermilion caret. Label above in 16px/600 muted ink.
- **Hover:** border darkens to `#8892aa`.
- **Focus:** 3px navy outline flush to the field, border turns navy.
- **Segmented control:** three joined 44px segments; selected segment is solid navy with white text; hover tints `head-tint`.

### Navigation
Tabs live in the 60px navy bar. Unselected tabs are `#b9c3d8` at 600 weight; hover and selected turn white; the selected tab carries a 4px `tab-underline` bar inset 12px from each side. Under 760px the tabs drop to their own full-width row.

### Timetable Block (signature)
The unit of the whole world. A course block is navy, 2px corners, bold code over a two-line-clamped title. A booking block is teal and not clickable. A changed block is vermilion. The predecessor of a change becomes a transparent block with a 1.5px dashed grey outline, faint ink, and its code struck by a 2px vermilion line that draws in over 420ms. New blocks set in with a 6px drop and fade (260ms, `cubic-bezier(0.16, 1, 0.3, 1)`).

### Verdict
The booking result, stated with its judge. Approved: teal tint, teal head with a check-circle icon, "Approved by the … strategy". Refused: red tint, red head with a cross-circle icon and the refusing rule. Neutral hint: head-tint background, muted ink, no motion. 4px corners, 12px × 14px padding.

### Tables
Header row on `head-tint`, 15px/700 muted ink; cells 12px × 16px over soft-rule hairlines; numbers right-aligned; rows are focusable and clickable. Old values in a row are struck in vermilion.

## Do's and Don'ts

### Do:
- **Do** use `correction` for any vermilion that carries text, and keep `tab-underline` for the text-free active-tab bar only.
- **Do** show a change as a struck predecessor plus a vermilion new block, with the strike line in `correction` at 2px.
- **Do** keep working text at 15px or above and body at 17px, with tabular figures, for projection.
- **Do** separate surfaces with 1px `rule` borders on the `blue-grey-ground`, flat.
- **Do** keep controls at a 44px minimum height with the 3px navy focus outline.
- **Do** respect `prefers-reduced-motion`: all animation and transitions switch off.

### Don't:
- **Don't** put white text on the contract vermilion `#e4572e` or contract teal `#2a9d8f`; both fail 4.5:1 at 15–17px.
- **Don't** add a fourth block colour to the timetable or use vermilion decoratively.
- **Don't** overwrite a schedule silently; the old slot must stay visible, struck.
- **Don't** build a stat-card dashboard or a sidebar shell; the timetable is the home view.
- **Don't** nest bordered cards inside panels or lift surfaces with drop shadows.
