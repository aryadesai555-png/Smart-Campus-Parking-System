# Smart Campus Parking & Permit Management System

A C++-based parking and permit management application designed to organize campus parking operations using object-oriented programming, custom data structures, and file persistence.

## Project Overview

The Smart Campus Parking & Permit Management System provides a menu-driven solution for managing campus vehicles, parking permits, parking lots, parking spaces, waitlists, and parking violations.

The project demonstrates core Data Structures and Object-Oriented Programming concepts through a practical campus parking scenario.

## Key Features

- **Vehicle Management:** Add and search for cars, motorcycles, and electric vehicles.
- **Permit Management:** Create and validate student, faculty, and visitor permits.
- **Parking Management:** Create parking lots and spaces, park vehicles, and remove vehicles.
- **EV Parking Rules:** Restrict EV-reserved spaces to electric vehicles.
- **Waitlist Management:** Maintain a queue and promote waiting vehicles when spaces become available.
- **Violation Management:** Record, display, and manage parking violations.
- **Occupancy Reports:** Display parking lot capacity and availability.
- **File Persistence:** Save and load application data using CSV files.
- **Backup Support:** Create backups of saved data.
- **Performance Monitoring:** Measure insertion, searching, deletion, and sorting operations using C++ Chrono.

## Technologies Used

- C++
- C++ Standard Library
- Object-Oriented Programming
- Templates
- File Handling
- CSV Data Storage
- `<chrono>` for performance measurement

## Object-Oriented Programming Concepts

The project implements the following OOP concepts:

### Inheritance and Polymorphism

**Vehicle hierarchy**
- Vehicle
- Car
- Motorcycle
- EV

**Permit hierarchy**
- Permit
- StudentPermit
- FacultyPermit
- VisitorPermit

Virtual functions allow derived classes to provide specialized behavior.

### Encapsulation

Class attributes are kept private and accessed through public methods, getters, and setters.

### Composition

The ParkingSystem manages parking lots, vehicles, permits, violations, and supporting components.

### Operator Overloading

Operator overloading is implemented in the project to support meaningful object comparisons and output.

### Templates

Generic data structures are implemented using C++ templates to support reusable operations with different data types.

## Data Structures Implemented

| Data Structure | Purpose |
|---|---|
| Hash Table | Vehicle and permit lookup |
| Queue | Parking waitlist management |
| Linked List | Violation storage |
| Vector | Dynamic storage of vehicles, permits, lots, and spaces |

The custom data structures demonstrate insertion, searching, deletion, traversal, and memory management.

## File Persistence

The application stores information in CSV files inside the `data/` directory.

| File | Stored Information |
|---|---|
| `vehicles.csv` | Vehicle records |
| `permits.csv` | Permit records |
| `parking_lots.csv` | Parking lot information |
| `parking_spaces.csv` | Parking space information and occupancy |
| `violations.csv` | Parking violation records |
| `performance.csv` | Performance measurement results |

Data can be saved and loaded across application sessions.

## Performance Testing

The project includes a performance monitoring component using the C++ `<chrono>` library.

The benchmark evaluates four operations:

- Insertion
- Searching
- Deletion
- Sorting

Each operation is measured using datasets of 1,000, 10,000, and 50,000 elements.

Results are recorded in `data/performance.csv` for analysis.

## Project Structure

```text
Smart-Campus-Parking-System/
│
├── include/
│   ├── FileManager.h
│   ├── HashTable.h
│   ├── LinkedList.h
│   ├── ParkingLot.h
│   ├── ParkingSpace.h
│   ├── ParkingSystem.h
│   ├── PerformanceMonitor.h
│   ├── Permit.h
│   ├── Queue.h
│   ├── Vehicle.h
│   └── Violation.h
│
├── src/
│   ├── main.cpp
│   ├── vehicle_test.cpp
│   ├── permit_test.cpp
│   ├── parking_space_test.cpp
│   ├── queue_test.cpp
│   ├── linked_list_test.cpp
│   ├── hash_table_test.cpp
│   ├── ev_parking_test.cpp
│   ├── parking_lot_test.cpp
│   ├── violation_test.cpp
│   ├── file_manager_test.cpp
│   └── performance_test.cpp
│
├── data/
│   ├── vehicles.csv
│   ├── permits.csv
│   ├── parking_lots.csv
│   ├── parking_spaces.csv
│   ├── violations.csv
│   └── performance.csv
│
├── README.md
└── .gitignore
```

## Installation and Execution

### Requirements

- macOS, Linux, or another environment with a C++17-compatible compiler.
- Git.

### Clone the Repository

```bash
git clone https://github.com/aryadesai555-png/Smart-Campus-Parking-System.git
cd Smart-Campus-Parking-System
```

### Compile

```bash
clang++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp -o parking_app
```

### Run

```bash
./parking_app
```

## Testing

Individual test programs are available in the `src/` directory to verify the major classes and data structures.

## Learning Outcomes

This project provides practical experience with:

- Designing class hierarchies and relationships.
- Implementing polymorphism and encapsulation.
- Building generic data structures using templates.
- Managing dynamic memory and deep copying.
- Implementing file persistence and error handling.
- Measuring algorithm performance.
- Organizing and testing a multi-file C++ application.

## Author

**Arya Desai**

Computer Science Student  
Concordia University Chicago

Linkedin : https://www.linkedin.com/in/arya-desai-7492b3359/
Youtube: https://youtu.be/-PF_ExP8lqU
https://youtu.be/pk98hpOrB7g?si=3OAOMvvK2yLmrRaJ

## Repository

[GitHub – Smart Campus Parking & Permit Management System](https://github.com/aryadesai555-png/Smart-Campus-Parking-System)
