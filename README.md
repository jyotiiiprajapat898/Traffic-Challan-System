# Traffic Violation & Challan System

## Project Overview

The Traffic Violation & Challan System is a console-based application developed using C++. It is designed to generate, store, search, and manage traffic violation challans.

The project demonstrates Object-Oriented Programming concepts, file handling, exception handling, and input validation.

## Features

- Generate new traffic challans.
- Manage different types of traffic violations.
- Calculate fines automatically.
- Detect repeat offenders.
- Apply double fines to repeat offenders.
- Store challan records in a file.
- Search challans using vehicle numbers.
- Display violation statistics.
- Validate user input.
- Handle runtime errors using exception handling.

## Types of Traffic Violations

| Violation Type | Base Fine |
|---|---:|
| Signal Jumping | ₹1000 |
| Over Speeding | ₹1500 |
| No Helmet | ₹500 |

Repeat offenders are charged double the base fine.

## Technologies Used

- C++
- Object-Oriented Programming (OOP)
- File Handling
- Exception Handling
- Git
- GitHub
- Visual Studio Code

## OOP Concepts Used

- **Inheritance:** Different violation classes inherit from the base Violation class.
- **Abstraction:** The Violation class contains pure virtual functions.
- **Polymorphism:** Different violation classes implement their own fine calculation and violation type.
- **Encapsulation:** Data members and member functions are organized within classes.

## Project Structure

```text
Traffic-Challan-System/
│
├── Traffic
