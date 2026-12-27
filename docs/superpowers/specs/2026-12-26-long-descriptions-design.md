# Long Weather Descriptions Design (issue #93)

**Date:** 2026-12-26
**Status:** Approved by Jesse

## Context

The description is drawn at 125pt and drops to 104pt when it is wider than 1100 px. Text still too wide at 104pt wraps at the screen edge and lands on the forecast panel. In about 14,300 recent observations from 40 US stations (chosen to include plenty of snow), 4.5% were too wide at 104pt.

```text
14 km/h                          [cat]
                                 82% 22C
Light Snow and Fog and
Blowing Snow
Today       Sun        Mon        Tue
```

## Decisions

- **Descriptions that fit today don't change:** same 1100 px limit for 125pt, and one line at 104pt whenever it reaches no further than the screen edge.
- **Everything longer goes on two lines at 104pt.** The second line sits on the existing baseline (y=620), and the first sits one row above it (y=497), below the wind speed and battery text.
- **Breaks only at spaces,** with as many words as fit on the first line. That leaves the shortest possible second line, so if any two-line split fits, this one does.
- **GFX wrapping is off while the description is drawn.** Text too long even for two lines is cut off at the screen edge and never reaches the panel.
- **The line break is a small pure function** that takes a width-measuring callback, so host tests can run it with the real font table.

## Approaches

- **Two lines at 104pt (chosen).** Stays readable across the room and adds no fonts.
- **One line, shrinking until it fits.** Simple, but some descriptions drop to 60pt and the longest to 50pt, and it adds up to four font faces to the firmware.

## Known limit

A long first line can cross the small warning at (860, 490). That warning only appears next to weather data in the rare "Invalid data values" case.

## Related: certificate error text (issue #19)

The message is 609 px wide at the error screen's 14pt font and has about 1100 px of room, so no code change is planned. Force a certificate error on the station, look at the screen, and close #19 if it reads correctly.
