# Description
A simple C++ Hex to Bin Assembler which supports comments and patterns.
# Comments & Pattern
1. Pattern `@ - @` - **@**\<Hex Pattern to repeat\>**-**\<Amount of times the pattern should be repeated\>**@**
2. Line Comment `:` - **:** Everything written after this symbol will be ignored till the next newline char
3. Multi-Line Comment `; ;` - **;** Everything written between this char will be ignored. **;**
# Usage
### ./BinAssembler \<input file name\> \<output file name\><br>
# Compilation
### gcc -o BinAssembler BinAssembler.cpp
