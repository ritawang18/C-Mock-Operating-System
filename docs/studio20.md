# Studio 20

1. Abstractfile has a default destructor that does not delete the pointer to the actual file. PasswordProxy destructor need to delete the pointer to the actual file to free the dynamically allocated memory and prevent a memory leak. PasswordProxy owns the file pointer and it is responsible the file pointer's lifetime and deleting the filepointer when the passwordproxy itself get destructed.
4. we created a password proxy and ran every public method on it, and printed out the return values, which returned what was expected.
5. We were failing where a test that was supposed to have write, append etc. return a nonzero value, but it was returning 0. We found the error was in our promptPassword function, where instead of just returning the output, it was also updating the password to be the output. 

