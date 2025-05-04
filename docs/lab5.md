# CSE 332 Lab Base
Repository for submitting lab work

Note: We will read this file as raw text rather than markdown.

Name: Rita Wang, Travis Kuo, Koji Wong
Lab #: 4

Document your lab work here according to the lab specification
Exit Codes:


Design Choices:


Errors encountered:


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
