# 🥠 Fortune Cookie CLI

A tiny C++ console program that prints a “fortune cookie” message for the current day.
* Loads fortunes from messages.txt - one message per line
* Picks a deterministic fortune based on the local date, so you get the same result all day.
* Includes a no-repeat window (set cap at 30 days). Supports any amount of messages.
* Works cross-platform. On Windows it enables UTF-8 console output for nicer text.

Tip: You can force a new shuffle by changing the salt value in the code.  

# Sample output

```
Your fortune message for today is:

The journey of a thousand miles begins with one step.
— Lao Tzu
```

# Compile and run

Prerequisites: a C++17 compiler.

## Windows

1) Build
```
cl /std:c++17 /EHsc fortune.cpp /Fe:fortune.exe
```

2) Run
```
.\fortune.exe
```


## Linux

1) Build
```
g++ -std=c++17 fortune.cpp -o fortune
```

2) Run
```
./fortune
```


## macOS

1) Build
```
clang++ -std=c++17 fortune.cpp -o fortune
```

2) Run
```
./fortune
```


# Updating messages

If you wish to update fortune messages:
1) Edit messages.txt - each fortune per line, to jump to next line use `\n`
2) Run the program, you don't need to recompile.