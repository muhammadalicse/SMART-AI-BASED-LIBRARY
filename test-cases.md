# Test Cases – Smart Library Management System

**Project:** Smart Library Management System  
**Course:** CSE-122 – Computer Programming Lab  
**Student:** Muhammad Ali  
**CMS ID:** 133-25-0036  
**University:** Sukkur IBA University  

## 1. Purpose

This document records the test cases for the submitted C++ library management application. It separates results that are visible in the supplied screenshots from operations that still need an actual execution screenshot. Expected results must not be reported as actual results until the program has been run.

## 2. Test Environment

- Application: Smart Library Management System
- Language: C++
- Interface: Console / terminal
- Test data: Predefined book catalogue
- Persistence file: `library_data.txt`

## 3. Executed Tests – Screenshot Evidence Available

| Test ID | Feature | Input / Action | Expected Result | Observed Result | Status |
|---|---|---|---|---|---|
| TC-01 | Book details | Display the selected book details (the supplied screenshot shows Harry Potter). | The selected book's information and availability are displayed. | Harry Potter book details and availability are visible in the supplied screenshot. | Observed |
| TC-02 | Search by title | Search using the exact text `harry porter`. | If no title matches the entered text, the program displays a no-match message. | No matching book was found for the entered spelling. This is not evidence of a successful search for `Harry Potter`. | Observed |
| TC-03 | Show all books | Select menu option `3`. | The catalogue is displayed. | The books list is visible in the supplied screenshot. | Observed |
| TC-04 | Main menu | Start/display the program menu. | The available numbered operations are displayed. | The menu is visible in the supplied screenshot. | Observed |
| TC-05 | Invalid menu choice | Enter menu choice `99`. | The program rejects the unsupported choice and displays an invalid-choice message. | The supplied screenshot shows the invalid-choice response. | Observed |

## 4. Additional Tests – Run Before Claiming Success

The following are useful functional checks, but their results have **not** been confirmed by the screenshots currently documented above.

| Test ID | Feature | Test Input / Action | Expected Result | Execution Status |
|---|---|---|---|---|
| TC-06 | Correct title search | Search for `Harry Potter` using menu option `1`. | Matching book details should be displayed if the title exists in the catalogue. | Not yet evidenced |
| TC-07 | Issue a book | Select option `5`; enter a valid available Book ID and a member name. | An issue record should be created and the available-copy count should decrease. | Not yet evidenced |
| TC-08 | Return a book | Select option `6`; enter the same Book ID and member name for an active issue. | The active issue should be closed and the available-copy count should increase. | Not yet evidenced |
| TC-09 | Invalid input | Enter an unsupported menu option such as `99`. | The program should display an invalid-choice message. | Screenshot evidence recorded in TC-05 |

## 5. Testing Notes

1. The title search in TC-02 used the exact spelling `harry porter`; it must not be described as a successful search for `Harry Potter`.
2. TC-05 records the invalid menu choice shown in the supplied screenshot.
3. Issue and return operations must not be marked as passed until they have actually been run and their outputs checked.
4. When adding new evidence, capture the input and the resulting console output clearly.
5. If the observed output differs from the expected result, record the actual output and investigate the issue instead of changing the result to “Passed.”

## 6. Conclusion

The available screenshots provide evidence for book-detail display, title-search behavior for the entered spelling, catalogue display, menu display, and invalid menu selection. Correct-title search and issue/return operations remain additional execution checks until their actual outputs are captured.
