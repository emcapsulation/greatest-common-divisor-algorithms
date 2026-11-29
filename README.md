# 2000+ Years of Searching for Faster Greatest Common Divisor Algorithms
This repo consists of several implementations of algorithms for finding the 
greatest common divisor of two unsigned 64-bit integer inputs. These can be 
found in gcdImpls.cpp.

The full tutorial and explanations can be found in my 
[YouTube Video](https://www.youtube.com/watch?v=DemGNkWeu7A).

main.cpp times each implementation against solving the GCD of 10 million pairs 
of integers in the range 0 to UINT64's maximum value.

In my YouTube video we go more into proofs and explanations. This code is 
provided "as is" for educational purposes! :)

# Running the Code
Requires C++20 at minimum. 
Also requires the Boost Library.

```
g++ main.cpp gcdImpls.cpp -std=c++20 -Wall -Werror -Wextra -Wpedantic -O3 -o main
./main
```

# Algorithms
## Naive Approaches
These simply try every possible factor from 1 to the minimum of the two inputs. 
The reverse naive approach tries each factor in reverse order and returns early 
after finding the first common factor.

Both of these implementations were very slow, so they are commented out in main. 
If you want to try them, I recommend reducing the range of what the inputs can 
be in the generateInput function.

## Euclidean Algorithm
Described in Euclid's Elements in 300 BC. The repeated subtraction approach 
involves subtracting the smaller value from the larger until one value reaches 
0. Then the gcd is the non-zero value. Note that you could also stop at the 
previous step - when the two values are equal. Then the gcd is the shared value. 

An improvement can be made here to instead replace the larger, a, with a % b, 
instead of a - b. Interestingly, the number of steps in this approach is no more 
than 5 times the number of base 10 digits in the smaller of the two inputs, by 
Lame's Theorem. 

## Binary GCD / Stein's Algorithm
Described by Josef Stein in 1967, although it may have also been known in 
Ancient China. This involves repeatedly applying the following properties until 
one value is 0:
* gcd(2a, 2b) = 2 x gcd(a, b)
* gcd(a, 2b) = gcd(a, b), where a is odd.
* gcd(2a, b) = gcd(a, b), where b is odd.

The implementation in this repo first strips common factors of two from both a
and b. Then it makes a odd prior to starting the loop. Inside the loop, b is 
made odd before replacing it with a - b to make it even before looping again. 

As this algorithm doesn't need modulo, it instead takes advantage of relatively 
fast operations - bit shifts and subtractions. A version where the subtraction 
is replaced with modulo is included for comparison purposes.

## The Mixed Binary Euclid Algorithm
Described by Sedjelmaci in 2009. This approach combines the Binary GCD Algorithm
with Euclid's Algorithm by not subtracting a from b, but instead subtracting 
a mod b from b, to further reduce the values.

This algorithm is one which can be selected by the Boost Library's implementation 
of the gcd function.

Sedjelmaci, S. M. (2009). The Mixed Binary Euclid Algorithm. Electronic Notes in 
Discrete Mathematics, 35, 169-176.

# Results
Results may vary by set-up, but for me, typically Stein's Algorithm was quickest,
followed by the Mixed Binary Euclid Algorithm.

# Thank You
I hope you enjoy the video and the code! :)