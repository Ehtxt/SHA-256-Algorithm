# SHA-256-Algorithm  
  
I wrote the SHA-256 code in C++ for the Book of Mark Hash  
  
References for the Pseudocode: https://en.wikipedia.org/wiki/SHA-2  
and the Text source: https://quod.lib.umich.edu/cgi/r/rsv/rsv-idx?type=DIV1&byte=4697892  
  
I wrote a C++ program which gives us a hash for the book of Mark, the text was taken from the link and copied to a text file as a plain text.  
  
We can build and compile the code by using  
g++ sha256_beginner.cpp -o sha256  
  
and run the text file by using  
./sha256 mark.txt  
  
The hash i have got for the file is - c029e9a52f9c77aacafb04fa4d2f959e73a80ec6fc1b00cda18a352c639fe077