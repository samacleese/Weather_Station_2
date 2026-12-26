# Three-Row Forecast Panel Design (issue #91)

**Date:** 2026-12-26
**Status:** Approved by Jesse

## Context

The bottom strip shows only the chance of precipitation for 4 days. Issue #91 adds each day's high/low, which needs three rows. Current conditions, battery, cat, day selection and sleep intervals stay as they are.

```text
Today       Sun        Mon        Tue
9/5         10/4       8/3        7/-1
95%         6%         87%❄       --%
```

After about 6pm the first column is tomorrow's weekday (existing behavior).

## Decisions

- **Weekday headers, not `Day1`** (Jesse's choice). Reuses the existing label code. Issue #91's text gets updated to match.
- **Celsius** (per the issue). Request `?units=si`, which returns whole °C values.
- **The issue's `temperature.value` is wrong for this endpoint.** `temperature` is a plain integer (checked live 2026-12-26). `temperatureUnit` is a sibling field.
- **A temperature whose unit isn't `"C"` counts as unknown**, so a °F number can never appear as °C.
- **Unknown temperature is `-999`** (same as `CurrentConditions`), because `-1` is a real temperature.
- **The `Precip:` prefix goes away.** The columns need the width, and `%` is clear enough.
- **Failure text:** `Forecast unavailable`, on the middle row.

## Approaches

- **Extend `PrecipForecast` (chosen).** One request already returns everything, and the issue asks for it.
- **Separate high/low client:** a second HTTPS fetch of the same JSON costs battery for nothing.
- **Rename to `DailyForecast`:** a better name now, but it adds churn unrelated to the feature. Can be done separately.

## Not included

A description long enough to wrap to a second line already overlaps the strip today, and will overlap more of the taller panel. Worth its own issue.
