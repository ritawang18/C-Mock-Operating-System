# CSE 332 Lab Base

**Name: Rita Wang, Travis Kuo, Koji Wong**
**Lab #: 5**

**Contribution:**
Rita Wang-Wrote catcommand, display command copycommand and Macrocommand. Debugged touchcommand, catcommand and copy command. Wrote documendation
Travis Kuo: Wrote touchcommand catcommand and extra credit. Debugged displaycommand and extra credit. Wrote documentation
Koji Wong: Wrote catcommand, lscommand. debugged all memory leaks, copycommand, and the rest of the lab. performed tests + fixes on remote desktop. Wrote documentation


**Exit Codes:**
0-success
3-null_file_pointer
4-file_already_exist_in_system
21-invalid_character
22-invalid_size
23-operation_not_supported
31-invalid_input
-7-quit
-3-command_exist
7-file_notin_system
8-file_is_open
6-file_wasnot_open
-77-file_addtosystem_failed
-66-file_creation_failed
-55-this_command_not_exist
301-invalid_display
392-command_does_not_exist
100-Invalid_ls_command
101-specify_file_removed
102-deletion_failed
293-command_not_exist
294-file_doesnot_exist
103-no_copy_file_name
104-file_extension_not_valid
105-copy_not_created
106-file_not_found
107-parse_error


**Errors encountered:**
- Exception=EXC_BAD_ACCESS(code=1,address=0x0)
  We got this error when running the combined command touch+cat+ds. We got his error because we didn't set an AbstractParsingStrategy for the combined MacroCommand.
  The error is fixed when we dynamically created a TouchCatDsParsingStrategy and set it as the strategy for the combined Macrocommand

- Exception=EXC_BAD_ACCESS(code=1,address=0x0)
  Got this error when trying to use copy to move a subset of a vector into a new input vector. It was throwing an exception because we were trying to use the beginning iterator, but no space was allocated yet. Instead we used a back inserter.

- Saying "Command Not Found" everytime we used a password proxy
  Had to due with using getline() and cin...
  the command prompt was running getline() without user input because there was a new line character still in the stream so this was solved by using cin.ignore()

- Files and commands weren't being deleted properly, memory leaks everywhere...
  We forgot to create the destructors for like every class, we solved this by deallocating files and commands in the destructors of the classes that hold them, for example, the file system calls delete on its files and command prompt calls delete on the commands.
  Also, videofile destructor calls delete on its image files.
  Another reason is that some base classes didn't define their destructor as virtual.

- Was failing to recognize certain commands
  We needed to configure it properly in main, by allocating and adding it to the command prompt BEFORE calling run on it.

- Copy and rename were not working properly with image and video files.
  It turned out to be an issue with the clone method. We were calling write to a new image file with the contents of read from the image file, however, it requires the size, so we push_back-ed the size into the vector before feeding it to the new image file.

- Failing to pass certain tests regarding display commands
  We used open file to retrieve access to the pointer, but we never closed them (resolved by using delete)

- Build warnings in CatCommand execute function
  We were missing several return values for certain cases. To fix this, I added missing return statements.

- Build warnings in TouchCommand execute function
  We were missing return pathways for different cases. To fix this, I added missing return statements for certain cases.

- Memory leak in CopyCommand
  In an edge case of CopyCommand where the newFile wasn't able to be properly added to the system, there was a memory leak where newFile wasn't being deleted. Adding conditional logic to deallocate the newFile memory fixed this.


**Test for the Whole Lab:**
Test 1: create file and write to the file without saving
/Users/ritawangyixuan/CLionProjects/oop-work-ritatraviskoji/cmake-build-debug/src/lab5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file1.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file1.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
1234
:q
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file1.txt

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$


Test 2: enter help to look up the list of commands and look up each command in details
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ help
cat
cp
ds
ls
rm
rn
touch
touch+cat+ds
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ help touch
touch creates a file, touch can be invoked with the command: touch <filename>
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ help cat
cat allows you to append to or overwrite a file, Usage: cat <filename> [-a]
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ help cp
copy command copy from a existing file to a new file name with the same extension: cp <file_to_copy> <new_name_with_no_extension>
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ q

Process finished with exit code 0


Test 3: improper commands without filenames
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$


Test 4: create a password protected file, write to the file and display the file with valid password
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file1.txt -p
What is the password?
lab5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file1.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
1234
:wq
Enter password:
lab5
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file1.txt
Enter password:
lab5
Password Correct!
1234
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$


Test 5: create a file and write to the file without saving
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
1234
:q
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file2.txt

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$


Test 6: create two text files, write to the two files and use ls and ls-m to display the filenames, file type and file size
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file1.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file1.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
1234
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.img
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X X X X3
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
file1.txt            file2.img

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls-m
Command not found.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls -m
file1.txt text 4
file2.img image 9
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$



Test 7: create a text file and append to the text file and display the text file. Create an image file, write to the file and display the file in the formatted and unformatted way
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
1234
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file.txt -a
1234
input data to be appended to the file. Enter :wq to save and quit, enter :q to quit without saving
lab5
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file.txt
1234
lab5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.img
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X X X X3
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file2.img
X X
X
X X
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file2.img -d
X X X X X
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$



Test 8: create a text file, write to the file and make a copy of the file. Wrote to the copy version and use ds to see the copy and the original versions are seperate from each other
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
123456
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cp file.txt file_copy
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file_copy.txt
123456
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file_copy.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
hello lab 5
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file.txt
123456
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file_copy.txt
hello lab 5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
file.txt             file_copy.txt

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls -m
file.txt text 6
file_copy.txt text 11
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$



Test 9: create an password-protected image file, write to the file and make a copy of the file. Wrote to the copy version and use ds to see the copy and the original versions are seperate from each other
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file.img -p
What is the password?
2618
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X X X X3
:wq
Enter password:
2618
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cp file.img file_copy
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file_copy.img
Enter password:
2618
Password Correct!
X X
X
X X
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file_copy.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
XXXXXXXXX3
:wq
Enter password:
2618
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file.img
Enter password:
2618
Password Correct!
X X
X
X X
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$



Test 10: create two text file, rename them, wrote to them and call ds to display their file name, type and size
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
this is lab 5
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rn file.txt new
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
new.txt              
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rn file2.txt new2
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
new.txt              new2.txt

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file1.txt
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds new.txt
this is lab 5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.txt
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat new2.txt
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
332 lab5
:wq
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds new2.txt
332 lab5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls -m
new.txt text 13
new2.txt text 8
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$



Test 11: rename command fails when the original file name is missing the type extension. Create a password protected image file, rename it, write to it and display it
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file1.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rn file1 new
The file to copy from is not found or is already opened
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file1.txt new
Command parameter does not exist
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rn file1.txt new
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.img -p
What is the password?
lab5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
XX X2
:wq
Enter password:
lab5
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rn file2.img new2
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds new2.img
Enter password:
lab5
Password Correct!
XX
X
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file2.img
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$



Test 12: Playing around with touch, rm and rn to create, copy and delete files. Used ls to check if the program correclty keep track of all the files operations
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.img -p
What is the password?
1234
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rm file2.img
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
file.txt             
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ copy file1.txt new
Command not found.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ copy file.txt new
Command not found.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cp file.txt new
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
file.txt             new.txt

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rn file.txt file2
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
file2.txt            new.txt

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rm file2.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
new.txt              
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$


Test 13: Create a password-protected image file and copy the file. If the password entered is incorrect any cat and ds command will fail
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.img -p
What is the password?
2618
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X X 2
:wq
Enter password:
1234
Password Incorrect!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X X 2
:wq
Enter password:
2618
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ copy file2.img new2
Command not found.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cp file2.img new2
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat new2
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat new2.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X XX2
:wq
Enter password:
1234
Password Incorrect!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat new2.img
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X XX2
:wq
Enter password:
2618
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds new2.img
Enter password:
2618
Password Correct!
X
XX
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds file2.img
Enter password:
2618
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$

Test 14: Enter "q" to quit the program at anytime
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.img -p
What is the password?
2618
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ q

Process finished with exit code 0



**Test For the Combined Command touch+cat+ds:**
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


**Extra Credit (Video File):**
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

**TESTING for extra credit:**
Test 1:
Creating, Writing:
$ touch+cat+ds video.mp4
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
XXXX2
XXX 2
X XX2
XXX2
:wq
XX
XX



XX
X



X
XX



X
XX



Video is created, saved and displayed as expected

Test 2:
Password, Appending, Cloning, Removing:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch vp.mp4 -p
What is the password?
lol
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat vp.mp4 -a
Enter password:
lol
Password Correct!
input data to be appended to the file. Enter :wq to save and quit, enter :q to quit without saving
XXXX XXXX3
:wq
Enter password:
lol
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds vp.mp4
Enter password:
lol
Password Correct!
XXX
X X
XXX


Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ rn vp.mp4 video
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
video.mp4            
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ds video.mp4
Enter password:
lol
Password Correct!
XXX
X X
XXX

Password prompt works as intended in touch-ing, appending, and renamed (copy + remove), still displaying its one frame video (a donut)

Test 4:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch+cat+ds video2.mp4
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
XXXXXXXXX3
XXX 2
X XX2
X X X X X3
:wq
XXX
XXX
XXX



XX
X



X
XX



X X
X
X X



Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$

The combined command touch+cat+ds works properly for the video files as it creates the file, write to the file and automatically display the file


Test 5:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch+cat+ds file1.mp4
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
XXXX XXX 3
XX X2
:wq
XXX
X X
XX



XX
X



Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file2.mp4 -p
What is the password?
lab5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat file2.mp4
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
X X 2
:wq
Enter password:
lab5
Password Correct!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls
file1.mp4            file2.mp4

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ ls -m
file1.mp4 video 2
Enter password:
lab5
Password Correct!
file2.mp4 video 1

This test shows that the ls command works properly to display the normal video file and the password protected video file. To display the file type and file size of the video file the program asked for the user to enter the password


Test 6:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch vp.mp4 -p
What is the password?
lab5
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ cat vp.mp4
input data to be written to the file. Enter :wq to save and quit, enter :q to quit without saving
XXXX XXXX3
:wq
Enter password:
1234
Password Incorrect!
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$

This test shows the password protected video file won't be sucessfully written if the password entered is incorrect