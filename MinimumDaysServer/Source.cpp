/***************************************************************
 *
 * Program: Determine the Minimum Number of Days Represented
 *          by a Sequence of Server Log Entries.
 *
 * Description:
 * Each log entry contains a timestamp in 12-hour format
 * (HH:MM a.m./p.m.) but does not include the calendar date.
 *
 * The program determines the minimum number of days required
 * to accommodate all log entries based on the following rules:
 *
 * 1. Logs are provided in chronological order.
 * 2. If a timestamp is earlier than the previous timestamp,
 *    it indicates the start of a new day.
 * 3. A maximum of 10 consecutive log entries may share the
 *    same timestamp. Any additional entries will need to
 *    be processed next day.
 *
 ***************************************************************/

#include <iostream>
#include <regex>

 /***************************************************************
  *
  * Sample input containing server log entries.
  *
  * Assumptions:
  * - Logs are ordered chronologically.
  * - Timestamps are in 12-hour format.
  * - Calendar dates are not included.
  *
  ***************************************************************/

std::string serverlogs[] = {
	"[09:00 a.m.]: Server started",
	"[09:01 a.m.]: Request A",
	"[09:02 a.m.]: Request B",
	"[10:15 a.m.]: Request C",
	"[11:59 P.m.]: Shutdown",
	"[01:01 a.m.]: Request z"
};

/*
 Structure to store parsed time stamp - HH (hour) MM (min) Meridiam (AM/PM)
*/

struct parsedTime {
	int hr;
	int min;
	std::string meridiem;
};


/*
 * Converts a parsed 12-hour timestamp into
 * minutes since midnight (24-hour representation).
 *
 * Examples:
 * 12:00 AM -> 0
 * 01:30 PM -> 810
 * 11:59 PM -> 1439
 */
int convertTimeIntoMins(const parsedTime& time);

int main() {

	/*
	* 
	*    Regex Parser - Raw String - Matches Format [09:15 a.m.
	*
	*    ( Literal [  (2 digit number) Literal : (2 digit number) (Aa or Pp Meridian) Literal . mM Literal dot ) 
	* 
	*				  |______________|           |______________| |_________________|
	*					^ Group 1                  ^ Group 2           ^ Group 3
 	*				   Captures hour               Captures min     Captures meridian 
	* 
	*    |_____________________________________________________________________________________________________|
	*                                   ^ Group 0
	* 
	*/
	
	std::regex pattern(R"(\[(\d{2})\:(\d{2}) ([apAP])\.[mM]\.)");

	// First log is assumed to belong to Day 1.
	int days = 1;

	// Stores the previous timestamp in minutes.
	int prev = -1;

	// Counts consecutive occurrences of the same timestamp.
	int count = 1;


	// Iterate over all the input logs

	for (auto s : serverlogs) {

		// Create smatch object that will help forming regex groups
		std::smatch match;

		// Extract timestamp components from the log entry.
		if (std::regex_search(s, match ,pattern)) {
			// Construct a parsed timestamp from the captured groups.
			parsedTime val = { 
				std::stoi(match[1]) , 
				std::stoi(match[2]), 
				match[3]
			};

			// Convert the timestamp into minutes since midnight.
			int mins = convertTimeIntoMins(val);

			/*****************************************************
			*
			* Day Detection Algorithm
			*
			* 1. If the current timestamp matches the previous
			*    one, increase the consecutive occurrence count.
			*
			* 2. If more than 10 consecutive entries share the
			*    same timestamp, the remaining entries must
			*    belong to the next day.
			*
			* 3. If the current timestamp is earlier than the
			*    previous timestamp, a day rollover has occurred.
			*
			*****************************************************/
			if (mins == prev) {
				count++;
				if (count > 10) {
					days++;
				}
			}
			else {
				// Start counting a new timestamp sequence.
				count = 1;

				// Time moved backwards, indicating a new day.
				if (mins < prev) {
					days++;
				}
			}
			prev = mins;
		}
	}
	std::cout << days;
	return days;
}

/*
 * Converts a 12-hour timestamp into the number
 * of minutes elapsed since midnight.
 */
int convertTimeIntoMins(const parsedTime& time) {

	int hrs = time.hr;

	// Midnight is represented as 00:xx.
	if (time.meridiem == "a" || time.meridiem == "A") {

		if (hrs == 12) {
			hrs = 0;
		}
	}
	// Afternoon/evening hours are converted to 24-hour format.
	else if (hrs != 12) {

		hrs += 12;
	}

	return hrs * 60 + time.min;
}

