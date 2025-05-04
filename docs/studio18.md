# Studio 18

1. Rita Wang, Travis Kuo, Koji Wong
2. If we had a concrete file system (with concrete file classes), 
adding a new concrete file type would mean having to change the concrete file system. 
However, with an abstract file system and abstract files, the concrete file type can be changed independently 
of the abstract file system. Also with the abstract file system, one could change the implementation
of the file system without affecting client code.

3. If we wanted to change the types of file types that are supported for different applications or different file systems, different concrete file factories could be created for this purpose.
Only a new concrete file type needs to be created if there is a new file type since everything is abstracted.
Given two file system implementations that manage the same types of files, the same factory can be used to create files for both since simple file system uses an abstract file factory.
If they manage different types of files, a new concrete factory would have to be created.

4. 
   AbstractFileSystem * system = new SimpleFileSystem();

   AbstractFileFactory * factory = new SimpleFileFactory();


    AbstractFile * file = factory->createFile("test.txt");


    AbstractFile * imgFile = factory->createFile("imgTest.img");

    system->addFile("test.txt", file);
    system->addFile("imgTest.img", imgFile);

    vector<char> lol = { 'X', ' ', 'X', ' ' , 'X', ' ' , 'X',' ' , 'X', '3' };

    file->write(lol);

    cout<<file->getSize()<<endl;
    cout<<file->getName()<<endl;
    file->read();
    cout<<file->append(lol)<<endl<<endl<<endl;

Output:
10
test.txt
X X X X X3
0


5. It depends on AbstractFile interface only because we just abstracted away the dependencies on the concrete file types from last studio.
