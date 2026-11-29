#!/bin/bash

shopt -s nullglob

apidir="build/crookededitorapi/"
kernalapidir="kernal/api"

currentdir=$(pwd)

mkdir $apidir

# get util headers
for dir in ./libs/utillibs/*; do 
    cd $dir
    for file in *.{h,hpp}; do
        echo $file;
        cp $file "$currentdir/$apidir"
    done

    cd $currentdir
done

#get kernal headers
for dir in ./$kernalapidir/*; do 
     cd $dir
     for file in *.{h,hpp}; do
          echo $file;
          cp $file "$currentdir/$apidir";
     done
     cd $currentdir
done

shopt -u nullglob
