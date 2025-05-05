# Studio 19

1. Rita Wang, Travis Kuo, Koji Wong 
2. We created an image file, then printed out the contents returned in the vector by the read function (nothing), then we filled it with a vector of an image, then we printed the contents of it again, which showed the image contents. 
3. The abstract file pointer is passed to the visitor and it dynamically calls the function corresponding to the concrete class, which passes itself as a parameter to the visit function of the corresponding type 
4. The visitor pattern uses delegation to externalize behaviors so the concrete file classes don't need to implement every operation. Instead, they accept the visitor and delegate the operations to the visitor. Instead of adding the function directly into the file interface we can define a new visitor. 
5. A negative effect of this is that if more file types are added, each concrete type and abstract type of the visitor has to be changed. This should not be used when there are always new file types being added.