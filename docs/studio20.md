# Studio 20

1.Rita Wang, Travis Kuo, Koji Wong
2.  Abstract file has a default destructor which does not delete the pointer to the actual file. PasswordProxy destructor need to deelte the pointer to the actual file to free the dynamically allocated memory and prevent memory leak. PasswordProxy owns the file pointer and it is responsible the file pointer's lifetime and deleting the filepointer when the passwordproxy itself get destructed.
4. We created a SimpleFileFactory and used the factory to create a text file. We then created a PasswordProxy with the text file pointer and the password “studio20”.  We called the read, write and append functions of the proxy. The three functions all asked for the password and operated properly when we inputted the correct password. We then checked the print result of the getName and getSize functions, which are correct.
5. We were failing where a test that was supposed to have write, append etc. return a nonzero value, but it was returning 0. We found the error was in our promptPassword function, where instead of just returning the output, it was also updating the password to be the output. 

