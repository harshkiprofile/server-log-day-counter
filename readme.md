# Server Log Analysis

A C++ program that determines the **minimum number of days** represented by a sequence of server log entries containing timestamps in **12-hour format** without calendar dates.

---

## Problem Statement

Each server log contains a timestamp in the following format:

```text
[HH:MM a.m.]: <message>
[HH:MM p.m.]: <message>
```

Example:

```text
[09:00 a.m.]: Server started
[09:01 a.m.]: Request A
[11:59 p.m.]: Shutdown
[01:01 a.m.]: Request Z
```

Since the log entries do not include the calendar date, the objective is to determine the **minimum number of days** required to accommodate all log entries.

### Assumptions

- Log entries are provided in chronological order.
- Timestamps are in **12-hour format**.
- Calendar dates are omitted.
- If the current timestamp is earlier than the previous timestamp, it indicates the start of a new day.
- A maximum of **10 consecutive log entries** may share the same timestamp. Any additional entries are assumed to belong to the following day.

---

## Sample Input

```cpp
std::string serverlogs[] = {
    "[09:00 a.m.]: Server started",
    "[09:01 a.m.]: Request A",
    "[09:02 a.m.]: Request B",
    "[10:15 a.m.]: Request C",
    "[11:59 P.m.]: Shutdown",
    "[01:01 a.m.]: Request Z"
};
```

## Output

```text
2
```

---

## Approach

The program processes each log entry in four steps:

1. Extract the timestamp using `std::regex`.
2. Parse the hour, minute, and meridiem (AM/PM).
3. Convert the timestamp into **minutes since midnight**.
4. Compare the current timestamp with the previous timestamp:
   - If the time decreases, a new day has started.
   - If more than 10 consecutive entries share the same timestamp, additional days are counted.

---

## Algorithm

```text
Initialize:
    days = 1
    previousTime = -1
    duplicateCount = 1

For each log entry:
    Parse timestamp
    Convert timestamp to minutes since midnight

    If currentTime == previousTime
        Increment duplicateCount
        If duplicateCount > 10
            days++

    Else
        duplicateCount = 1

        If currentTime < previousTime
            days++

    previousTime = currentTime

Return days
```

---

## Time Conversion

The program converts every timestamp into minutes since midnight.

| Input | Minutes |
|-------|---------:|
| 12:00 AM | 0 |
| 09:15 AM | 555 |
| 12:00 PM | 720 |
| 01:30 PM | 810 |
| 11:59 PM | 1439 |

This simplifies chronological comparisons.

---

## Time Complexity

| Operation | Complexity |
|-----------|-----------:|
| Regex Parsing | O(L) |
| Processing all logs | O(N × L) |

Where:

- **N** = Number of log entries
- **L** = Length of each log entry

For fixed-length timestamps, the overall complexity is effectively:

```text
O(N)
```

---

## Space Complexity

```text
O(1)
```

Only a few variables are maintained while iterating through the logs.

---

## Features

- Uses **Modern C++**
- Parses timestamps using `std::regex`
- Converts 12-hour time into 24-hour representation
- Detects day rollovers
- Handles duplicate timestamp constraints
- Modular implementation with helper functions
- Well-documented code

---

## Future Improvements

- Validate timestamp ranges directly within the regular expression.
- Introduce a `Time` class to encapsulate parsing and conversion logic.
- Support 24-hour timestamps.
- Read logs from a file instead of a hardcoded array.
- Add unit tests for edge cases.

---

## Learning Outcomes

This project demonstrates:

- Regular Expressions (`std::regex`)
- `std::smatch`
- String parsing
- Time conversion algorithms
- Clean code practices
- Edge-case handling
- Algorithm design
- C++ function design using `const` references


### Visual Studio

Open the solution and press **Ctrl + F5** to build and run.

---

## License

This project is intended for educational and learning purposes.