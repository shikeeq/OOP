#include <iostream>
#include <iomanip>
#include <ctime>
#include <vector>
#include <sstream>

bool isLeapYear(int year) {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

int daysInMonth(int month, int year) {
    std::vector<int> days = {31, (isLeapYear(year) ? 29 : 28), 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return days[month - 1];
}

std::vector<std::string> getMonthLines(int month, int year, int width) {
    std::vector<std::string> monthNames = {
        "January", "February", "March", "April", "May", "June", "July", "August", "September",
        "October", "November", "December"
    };

    struct tm timeInfo = {};
    timeInfo.tm_year = year - 1900;
    timeInfo.tm_mon = month - 1;
    timeInfo.tm_mday = 1;
    mktime(&timeInfo);

    int firstDayOfWeek = timeInfo.tm_wday;
    int totalDays = daysInMonth(month, year);

    std::vector<std::string> lines;

    std::string monthLine = monthNames[month - 1];
    int spacesBefore = (width - monthLine.length()) / 2;
    int spacesAfter = width - monthLine.length() - spacesBefore;

    monthLine = std::string(spacesBefore, ' ') + monthLine + std::string(spacesAfter, ' ');
    lines.push_back(monthLine);

    std::vector<std::string> week(7, "    ");
    for (int i = 0; i < firstDayOfWeek; ++i) {
        week[i] = "    ";
    }

    int dayIndex = firstDayOfWeek;
    for (int day = 1; day <= totalDays; ++day) {
        std::ostringstream dayStream;
        dayStream << std::setw(4) << day;
        week[dayIndex] = dayStream.str();

        dayIndex++;

        if (dayIndex == 7) {
            lines.push_back(week[0] + week[1] + week[2] + week[3] + week[4] + week[5] + week[6]);
            week = std::vector<std::string>(7, "    ");
            dayIndex = 0;
        }
    }

    if (dayIndex != 0) {
        lines.push_back(week[0] + week[1] + week[2] + week[3] + week[4] + week[5] + week[6]);
    }

    return lines;
}

void printYear(int year, int monthsPerRow, int width) {
    std::vector<std::vector<std::string>> monthsLines(12);
    std::vector<int> monthRows(12, 0);
    for (int month = 1; month <= 12; ++month) {
        monthsLines[month - 1] = getMonthLines(month, year, width);
        monthRows[month - 1] = monthsLines[month - 1].size();
    }

    for (int row = 0; row < (12 + monthsPerRow - 1) / monthsPerRow; ++row) {
        int maxRowsInRow = 0;
        for (int i = 0; i < monthsPerRow; ++i) {
            int monthIndex = row * monthsPerRow + i;
            if (monthIndex < 12) {
                maxRowsInRow = std::max(maxRowsInRow, monthRows[monthIndex]);
            }
        }

        for (int lineIndex = 0; lineIndex < maxRowsInRow; ++lineIndex) {
            for (int i = 0; i < monthsPerRow; ++i) {
                int monthIndex = row * monthsPerRow + i;
                if (monthIndex < 12) {
                    if (lineIndex < monthRows[monthIndex]) {
                        std::cout << std::setw(width) << monthsLines[monthIndex][lineIndex];
                    } else {
                        std::cout << std::setw(width) << "";
                    }
                }
                if (i < monthsPerRow - 1 && monthIndex < 12) {
                    std::cout << "  ";
                }
            }
            std::cout << std::endl;
        }
    }
}

int main() {
    int year, monthsPerRow;

    std::cout << "Enter the year: ";
    std::cin >> year;

    std::cout << "Enter the number of months per row: ";
    std::cin >> monthsPerRow;

    int width = 30;

    printYear(year, monthsPerRow, width);

    return 0;
}
