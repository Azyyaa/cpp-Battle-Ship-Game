# 🚢 Battleship – C++ Console Game

A console-based implementation of the classic **Battleship game**, developed using **C++**.

The game allows a player to compete against a computer opponent on a **10×10 grid**. Ships can be placed manually or randomly, and players take turns attacking each other's fleets until all ships belonging to one side are destroyed.

## ✨ Features

- **Manual and random ship placement** – Choose how to arrange your fleet.
- **Computer-generated layouts** – The computer randomly places its ships.
- **Computer opponent** – The computer attacks using randomized coordinates.
- **Hit and miss detection** – Tracks successful and unsuccessful attacks.
- **Ship destruction detection** – Identifies when an entire ship has been sunk.
- **Remaining ships counter** – Displays how many enemy ships are still afloat.
- **Input validation** – Prevents invalid coordinates and repeated attacks.
- **Automatic buffer marking** – Marks surrounding cells after a ship is destroyed.
- **Win/loss detection** – Determines the winner when one fleet is completely destroyed.

## 🛠️ Technologies Used

- **Language:** C++
- **Libraries:** iostream, string, limits, cstdlib, ctime
- **Environment:** Visual Studio Code

## 🎮 Game Rules

Each player has a fleet of 10 ships:

| Ship Type | Quantity |
|---|---:|
| Four-deck | 1 |
| Three-deck | 2 |
| Two-deck | 3 |
| One-deck | 4 |

Ships cannot touch each other, including diagonally.

## 🎯 Project Purpose

This project was developed to practice and strengthen fundamental C++ programming skills, including:

- Functions and modular programming
- Two-dimensional arrays
- Loops and conditional statements
- Recursion
- Random number generation
- Input validation
- Game logic and problem-solving

---

**Author:** Aziza Ahmadova
