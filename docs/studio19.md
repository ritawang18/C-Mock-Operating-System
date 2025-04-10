# Studio 19

1. Rita Wang, Travis Kuo, Koji Wong
2. We created an image file, then printed out the contents returned in the vector by the read function (nothing), then we filled it with a vector of an image, then we printed the contents of it again, which showed the image contents.
3. The abstract file pointer is passed the vistor and it dynamically calls the function corresponding to the concrete class, which passes itself as a parameter to the visit function of the corresponding type in the visitor
4. To run the algorithm associated with the visitor object, it needs to know what the derivied type of object it is being run on, but it isn't able to figure it out without delegating the task to the base class through a dynamical function call. 
5. 