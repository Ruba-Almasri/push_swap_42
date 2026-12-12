*This project has been created as part of the 42 curriculum by rawabdal, rualmasr.*

# Push_swap

## Description

Push_swap is a project focused toward sorting a list of numbers using only 2 stacks and a limited set of operations. The program calculates the numbers' disorder (how close to being sorted the list is), and chooses an algorithm based on it, and has the option to select a specific algorithm, including simple, medium, and complex. The bench option also prints all operations and algorithm used.

## Instructions

1. Prerequisites

To compile and run this project, you will need:
- A C compiler (cc, gcc, or clang)
- make

2. Compilation

Clone the repository and navigate to the project directory:
```bash
git clone https://github.com/Ruba-Almasri/push_swap_42
cd push_swap
```

Run make to compile the push_swap executable:
```bash
make
```

3. Execution

Run the program by passing a list of unique integers as arguments (either as separate arguments or inside a single string):
```bash
./push_swap 2 1 3 6 5 8
```

Or:
```bash
./push_swap "2 1 3 6 5 8"
```

The program will output the shortest sequence of stack operations needed to sort the numbers in ascending order.

4. Options

You can select the specific sorting algorithm and you can select "bench" to print all operations and algorithm used:

```bash
./push_swap --bench --simple 1 4 3 7 2
```

• --bench prints number of operations used + sorting algorithm selected.

• --simple defaults to insertion sort (greedy) O(n^2)

• --medium defaults to chunk-based sorting O(n√n)

• --complex defaults to merge sort O(nlog(n))


5. Makefile Rules

• make — Compiles the push_swap executable.

• make clean — Removes all object (.o) files.

• make fclean — Removes all object files and compiled executables.

• make re — Performs a full recompilation (fclean followed by all).

## Resources

### References

[push_swap medium article on best algorithms to use](https://medium.com/@Selbouka/push-swap-easy-algorithm-56fd19bf2ee8)

[push_swap toolkit - tests and visualizes results](https://github.com/anachiossi/push_swap_toolkit)

### AI Usage

AI was used solely for error-checking purposes and for researching code, algorithm, and logic concepts. It was not used to generate code or write solutions on our behalf.

## Algorithm Selections

Algorithms were chosen in terms of time complexity. Disorder is calculated first in order for the program to choose the most appropriate algorithm on the stack. Simple sorting is used for almost sorted stacks, using insertion sort (greedy), with an O(n^2) time complexity. Complex sorting is used for very unordered stacks. It uses merge sort with a time complecity of O(nlog(n)). Medium sorting is used for stacks that are somewhere in the middle. It uses chunk-based sorting with a time complexity of O(n√n).