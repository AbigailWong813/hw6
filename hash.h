#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <vector>
#include <ctime>
#include <cstdlib>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        int loop_number = k.length()/6;
        int remainder = k.length()%6;

        unsigned long long w[5] = {0,0,0,0,0};

        
        for (int idx = 0; idx < loop_number; ++idx){
          int end = k.length() - idx * 6;
          int start = end - 6;
          for(int j=start; j<end; j++){
            w[4 - idx] = w[4 - idx] * 36 + letterDigitToNumber(k[j]);
          }
        }
        if(remainder!=0){
          for (int i=0; i<remainder; i++){
            w[4 - loop_number] = w[4 - loop_number] * 36 + letterDigitToNumber(k[i]);
          }
        }

        HASH_INDEX_T hash = 0;
        for(int i=0; i<5; i++){
          hash+=(rValues[i]*w[i]);
        }
        
        return hash;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
      char lower = std::tolower(letter);
      if(lower>='a' && letter <='z'){
        return lower - 'a';
      }else{
        return letter - '0' + 26;
      }
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
