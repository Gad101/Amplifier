# Quine-McCluskey Logic Minimization

## Table of Contents
* [Project Overview](#project-overview)
* [Features](#features)
* [TestCase File Format](#testcase-file-format)
* [Code Explanation](#code-explanation)
* [Testing](#testing)
* [Deliverables](#deliverables)

## Project Overview

The Quine-McCluskey Logic Minimization project aims to implement a C/C++ program that utilizes the **Quine-McCluskey algorithm** to minimize Boolean expressions. This algorithm is essential in digital design for simplifying Boolean functions, making them more efficient to implement in hardware, such as logic gates and circuits.

The project focuses on reading a Boolean function from an input file, identifying prime implicants (PIs), selecting essential prime implicants (EPIs), and generating a minimized Boolean expression. The program also includes an advanced task of generating a Verilog module for the minimized Boolean function using Verilog Primitives.

## Features

The project involves the development of a C/C++ program that will perform the following tasks:

1. **Read Boolean Function Input:**
   - The program will read a Boolean function specified in a text file. This function will include:
     - **Minterms/Maxterms** (designated with `m` or `M`).
     - **Don’t-care terms** (designated with `d`).
     - The first line will specify the number of variables in the Boolean function.
     - The second line will list the minterms or maxterms.
     - The third line will list the don't-care terms.

2. **Prime Implicant (PI) Generation:**
   - The program will identify and print all **prime implicants** (PIs) of the Boolean function.
   - Each PI will include its minterms, don't-care terms, and binary representations.

3. **Essential Prime Implicant (EPI) Identification:**
   - From the list of PIs, the program will determine and print **essential prime implicants** (EPIs).
   - The program will also display any uncovered minterms.

4. **Minimized Boolean Expression:**
   - The program will derive and print the minimized Boolean expression.

5. **Verilog Module Generation (Bonus):**
   - The program will generate a **Verilog module** based on the minimized Boolean expression using **Verilog Primitives**.

## TestCase File Format

The program expects an input text file with the following structure:

1. **First Line:** The number of variables in the Boolean function (Integer).
2. **Second Line:** A comma-separated list of minterms (denoted by `m`), maxterms (denoted by `M`), or both.
3. **Third Line:** A comma-separated list of don’t-care terms (denoted by `d`).

Example input:
<br /> 3
<br /> m1,m2,m4,m7
<br /> d0,d6


This input specifies:
- 3 variables.
- Minterms: 1, 2, 4, and 7.
- Don’t-care terms: 0 and 6.

## Code Explanation

### Data Structures
- **Vectors:** Used to store minterms, don't-cares, and the groupings of the terms during iteration.
- **Pairs:** Used to store both the binary representation of the terms and the list of original minterms it covers.
- **Bitsets:** Used to efficiently count the number of ones in the respective binary representations.
- **Sets and unordered sets:** Used to avoid duplicates and track the terms that have been processed.
- **Maps (unordered\_map):** Used to relate prime implicants to the minterms they cover in the PI chart.

### Execution Flow
1. The program starts by parsing the input file and validating the contents.
2. The PI table and PI chart are solved, and the minimized Boolean expression is derived.
3. It generates prime implicants and identifies essential ones.
4. The minimized Boolean expression is printed, along with the Verilog module.

## Testing

The repository contains 10 test cases to demonstrate the functionality of the program, including:
- **Functionality tests** for different Boolean functions.
- **Up to** 20 variable test cases.
  
Test cases are located in the `tests/` folder and can be executed by running the program with the test file as input.

## Deliverables

- Readme File: This file provides an overview of the project and its features.

- Source Code: Fully documented and uploaded to the repository.

- Report: A detailed PDF discussing the design, challenges, testing, and contributions of each team member.
