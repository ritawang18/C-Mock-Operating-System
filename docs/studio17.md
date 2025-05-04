# Studio 17
1. Rita Wang, Travis Kuo, Koji Wong
2. We tested by using the input given in the instructions and calling all of the methods on it to check for desired output.

vector<char> lol = { 'X', ' ', 'X', ' ' , 'X', ' ' , 'X',' ' , 'X', '3' };
ImageFile file1("file1");
file1.write(lol);
cout<<file1.getSize()<<endl;
cout<<file1.getName()<<endl;
file1.read();
cout<<file1.append(lol)<<endl;

Output:
   10
   file1
   X X
    X
   X X
   1

3. The benefit is that it makes the code more flexible. If functionality needs to be changed or extended, it can be done so in the implementation without affecting client code as much.

4. Since files are managed through the AbstractFile interface, most of the code can remain untouched, however, createFile() needs to be edited to detect files with extensions corresponding to the music file.
