#! /bin/bash

./getdevheaders.sh > /dev/null

cd build
cmake .. -DCMAKE_BUILD_TYPE=Debug
make

if (( $? == 0)); then  
    cd bin
    ./CrookedEditor file=./tester.txt
fi
