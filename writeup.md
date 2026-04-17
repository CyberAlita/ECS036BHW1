# Google Test And Debugging Writeup

## Things I Thought To Test
1. See if an array containing {1, 2, 3} copies exactly as 1 2 3.
2. See if an array containing {2, 3, 1} sorts into 1 2 3.
3. See if an array containing {1, 2, 3} copies exactly as 1 2 3.
...

## Bugs

### Bug 1

### Location

Line number(s) of the bugs.
Line #36 (sorting.cpp)

```c++
int* copy = ar;
```

### How the bug was located

I found this bug by noticing the fail of the compiler because of the unused variable len. This indicated that the length of the array was not being used, indicating the array wasn't being copied for the length of the array.

### Description

This bug copies the address of ar to int copy, rather than the content of ar. 

### Fix 

I fixed this by ensuring that copy's pointer pointed to a new array and then ensuring that each value in ar got copied to copy.

```c++
  int* copy = new int[len];
  for (int i = 0; i < len; ++i) {
    copy[i] = ar[i];
  }
```

### Bug 2

### Location

Line number(s) of the bugs.
Line #36 (formatting.cpp)

```c++
    sscanf(argv[i], "%d", ar_out[i]);
```

### How the bug was located

This but was located because there was a compiling error on line 36. 

### Description

This bug is that sscanf is looking for an array to write to, but only has the value of the integer at i. There is also a bugsince ar_out should start at index 0, but currently starts at 1.

### Fix

By adding an ampersand to the front of ar_out[i], I made it instead pass by reference. This now passes the address tat the array is at, rather than the value that the array holds at i. Also subtract 1 from the index of ar_out to ensure it starts from 0.

```c++
    sscanf(argv[i], "%d", &ar_out[i - 1]);
```

### Bug 3

### Location

#17 (formatting.cpp)

```c++
  for(int i = 0; i < len; --i){
```

### How the bug was located

When looking through the formatting.cpp file to understand what the code was doing, I realized that it was printing through an array starting from i = 0.

### Description

Reducing i in the for loop instead of increasing it will cause ar[-1] and ar [-2], etc. to print, which will break the code. If it's printing through an array, i should be increasing.

### Fix

Changed --i to i++.

```c++
  for(int i = 0; i < len; i++){
```