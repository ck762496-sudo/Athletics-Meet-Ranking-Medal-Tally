Athletics Meet Ranking & Medal Tally

1. Project Information

- Project Title: Athletics Meet Ranking & Medal Tally
- Domain: Sports Management
- Programming Language: C++
- Project Type: Console-Based Application
- Difficulty Level: Medium

2. Project Description

The Athletics Meet Ranking & Medal Tally is a C++ console-based application designed to manage athletics competitions.

It allows users to enter athlete details, college names, and event results. The system automatically ranks athletes, awards Gold, Silver, and Bronze medals, and generates a college-wise medal tally.

The project uses function templates to sort different types of event results using a single sorting function.

3. Project Objectives

- To use function templates for different data types.
- To store athlete information using arrays of objects.
- To rank athletes based on their performance.
- To award medals automatically.
- To generate a college-wise medal tally.
- To handle invalid inputs and tied results.

4. Key Features

1. Enter the number of athletes.
2. Enter athlete ID, name, and college name.
3. Enter results for three athletics events.
4. Sort timed events in ascending order.
5. Sort distance events in descending order.
6. Automatically assign ranks and medals.
7. Handle tied results.
8. Validate invalid inputs.
9. Display college-wise medal tally.

5. Events Included

Event| Type| Ranking Rule
100 Meter Race| Timed| Lower time is better
Long Jump| Distance| Higher distance is better
Shot Put| Distance| Higher distance is better

6. OOPS Concepts Used

- Classes and Objects: Used to represent athletes, events, and medal tallies.
- Function Templates: Used to sort different data types using one function.
- Array of Objects: Used to store multiple athlete records.
- Constructors: Used to initialize objects.
- Structures of Data: Athlete and event information is organized using classes.

7. Suggested Classes

- "Athlete" – Stores athlete ID, name, and college.
- "EventResult" – Stores event name and event type.
- "MedalTally" – Stores Gold, Silver, and Bronze medal counts.

8. Function Template

The project uses the following function template:

template <typename T>
void sortResults(T values[], int indices[],
                 int n, bool ascending);

This function works with different data types such as "int" and "float".

- Ascending order is used for timed events.
- Descending order is used for distance events.

9. Technologies Used

- C++
- Object-Oriented Programming
- Function Templates
- Arrays
- Bubble Sort

10. How to Run the Project

1. Open a C++ compiler such as Code::Blocks, Dev-C++, or Programiz Online Compiler.
2. Create a new file named "main.cpp".
3. Copy the project source code.
4. Paste the code into the compiler.
5. Compile and run the program.
6. Enter athlete details and event results.
7. View rankings and the final medal tally.

11. Expected Output

The program displays:

- Athlete details.
- Event-wise rankings.
- Gold, Silver, and Bronze medals.
- College-wise medal tally.
- Total medals won by each college.

12. Conclusion

The Athletics Meet Ranking & Medal Tally project helps manage sports competitions easily and efficiently. It demonstrates the use of Object-Oriented Programming, function templates, and arrays of objects in C++.

It reduces manual ranking work and automatically calculates athlete positions and college-wise medal counts.

---

Project Title: Athletics Meet Ranking & Medal Tally

Developed Using: C++
