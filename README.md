# Question Bank & Paper Generator (C++)

A C++ console application for managing a question bank, validating inputs with custom exceptions, and generating balanced exam paper sets (`Set A`, `Set B`, etc.) with manual dynamic memory management following the Rule of Three.

## Features

* **Question Bank Management (`QuestionBank`):** Store questions with a unique ID, topic, question text, and marks, while preventing duplicate IDs or exceeding bank capacity.
* **Balanced Paper Set Generation (`PaperSet`):** Sort available questions by marks and distribute them across multiple paper sets (`Set A`, `Set B`, ...), automatically calculating total marks and estimated time (`marks * 2` minutes per question).
* **Custom & Standard Exception Handling:** Throws and catches `InvalidInputException`, `BankTooSmallException`, `std::overflow_error`, and `std::exception` to handle invalid inputs, non-numeric menu/field entries, and insufficient questions cleanly.
* **Rule of Three Memory Safety:** Implements copy constructors, copy assignment operators, and destructors in `PaperSet` and `QuestionBank`, along with exception-safe cleanup during set generation and in `main()`.
* **Interactive CLI Menu:** Pre-seeds 10 sample questions across OOP, Memory, Data Structures, Algorithms, OS, and C++ Basics, with options to display all questions, add custom questions, generate paper sets, and exit.

## Project Structure

* `questionbank.cpp` — Contains custom exception classes, `Question`, `PaperSet`, `QuestionBank`, sample seeding/input helpers, and the interactive `main()` driver.

## Build and Run

### Using `g++`

```bash
g++ -std=c++17 -Wall -Wextra questionbank.cpp -o questionbank
./questionbank
