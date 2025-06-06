avc: avc.o
    c++ -o avc avc.o -l e101
avc.o: avc.cpp
    c++ -c avc.cpp
clean:
    rm * .o
    
