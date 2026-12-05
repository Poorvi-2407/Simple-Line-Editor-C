
# SIMPLE LINE EDITOR IN C
## Help Guide

### 1. Introduction

The Simple Line Editor is a command-line text editor developed using the C programming language.

It allows users to insert, delete, display and search lines of text. It also supports saving and loading documents using text files.

### 2. Features

The editor supports the following features:

1. Insert a line
2. Delete a line
3. Display the document
4. Search for a word
5. Save the document
6. Load a document
7. Count the total number of words
8. Exit the editor

### 3. Commands and Usage

**1. Insert a Line**

Adds a new line at the specified position.

Example:
- Select option: 1
- Enter line number: 1
- Enter text: Hello World

**2. Delete a Line**

Deletes a line using its line number.

Example:
- Select option: 2
- Enter line number: 1

**3. Display Document**

Displays all the lines currently stored in the editor with their line numbers.

Example:
- Select option: 3

**4. Search a Word**

Searches for a particular word in the document and displays the matching lines.

Example:
- Select option: 4
- Enter word: Hello

**5. Save Document**

Saves the current document into a text file.

Example:
- Select option: 5
- Enter filename: document.txt

**6. Load Document**

Loads the contents of an existing text file into the editor.

Example:
- Select option: 6
- Enter filename: document.txt

Note: Loading a file replaces the current document contents.

**7. Word Count**

Displays the total number of words in the document.

Example:
- Select option: 7

**8. Exit**

Closes the line editor and releases the allocated memory.

Example:
- Select option: 8

### 4. How to Compile and Run

Open the terminal in VS Code.

Compile the program using:

```bash
gcc line-editor.c -o line-editor
```

Run the program on Windows using:

```bash
.\line-editor.exe
```

### 5. Conclusion

The Simple Line Editor demonstrates the use of arrays, pointers, dynamic memory allocation, functions and file handling in C. It provides basic text editing operations through a simple menu-driven interface.
