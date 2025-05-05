# CSE 332 Lab Base
Repository for submitting lab work

Note: We will read this file as raw text rather than markdown.

Name: Rita Wang, Travis Kuo, Koji Wong
Lab #: 5
Contribution:
Rita Wang-Wrote catcommand, display command copycommand and Macrocommand. Debugged touchcommand, catcommand and copy command
Travis Kuo: Wrote touchcommand catcommand and extra credit. Debugged displaycommand and extra credit
Koji Wong: Debugged the rest of the lab, checked for memory allocation and completed documentation





Document your lab work here according to the lab specification
Exit Codes:


Design Choices:


Errors encountered:




Test For the Combined Command touch+cat+ds:
We created a combined command touch+cat+ds that combines the touch, cat and ds command. Here are the test cases we ran:
Test 1:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch+cat+ds file1.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
1234
:wq
1234
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.

The combined command creates the file, call cat to write to the file and immediately display the file content, which is printed out to the console after :wq

Test 2:
$ touch+cat+ds file2.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
3456
:q

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.

In this test we entered ":q" to quit without saving, the next line prints out the file content, which should be empty

Test 3:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch+cat+ds file3.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X X X X3
:wq
X X
X
X X
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.

In this test we created an image file and entered the file content. The program automatically displays the file content in a formatted way

Test 4:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch+cat+ds file3.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X X X X3
:wq
X X
X
X X
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch+cat+ds file3.img
File unable to be added to system
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.

This test is the continuation of the last test. file3.img has been already created. When I call the touch+cat+ds file3.img the programs print out :
"File unable to be added to system
Command failed."
because file3.img has already been created and written





Extra Credit (Video File):
- The VideoFile was implemented as a composition of image files. It inherited the AbstractFile interface to be able to interact with the other commands without much changing of other classes.
  - Implementation of functions:
    - getSize
      - now returns how many frames there are in the video
    - getName
      - returns the name of file(same functionality)
    - write
      - each line in write is processed as an image file, for each line (if valid input), an image file is created and added to the vector of image files.
    - append
      - adds a single frame to the video, process is described in write
    - read
      - returns all characters in order of the file by concatenating the outputs of read from each of the image files.
    - accept
      - same functionality as others
    - clone
      - creates a new video file and iterates through each of the frames/image files to append to the new file.
    - readFrames
      - returns the vector containing the frames (image files) in the video, used for formatted printing. 

Testing:
