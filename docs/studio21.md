# Studio 21
1. Rita Wang, Travis Kuo, Koji Wong 
2. We need to create a virtual destructor because when a object of a class that derives from AbstractCommand get destroyed, the derived class's destructor will be called first and AbstractCommand's destructor will be called later. The derived class's destructor override base class's destructor. If the base class's destructor is not defined as virtual, only the based class's destructor will be called when a derived object get deleted. 
3. The CommandPrompt class is reusable and flexible because it doesn't need to know the actual type of file system and file factory it need to create based on the command and the type of file in the system. The CommandPrompt class use pointers to the AbstractFilesystem and AbstractFactory to set the file system and file factory, which doesn't require it to know the concrete type of the system and factory. 
4. tests we ran in studio21.cpp: We created the Simplefilesystem object and SimplefileFactory object, call setFileSystem() and setFileFactory(). We then created the CommandPrompt object cp, a TouchCommand object ct and added ct to cp. Finally we called run()

test we ran in studio21.cpp:
We created the Simplefilesystem object and SimplefileFactory object, call setFileSystem() and setFileFactory(). We then created the CommandPrompt object cp, a TouchCommand object ct and 
added ct to cp. Finally we called run()

test:
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ help
help
touch
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ help touch
help touch
touch creates a file, touch can be invoked with the command: touch <filename>
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ q
q

Process finished with exit code 0

Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file1
touch file1
File unable to be created.
Command failed.
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ touch file1.txt
touch file1.txt
Enter a command, q to quit, help for a list of commands, or help followed by a command name for more information about that command.
$ q
q

Process finished with exit code 0