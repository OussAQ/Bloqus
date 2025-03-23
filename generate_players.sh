#!/bin/bash

# create x number of files in a specific dir
# fails if no argument given
# deletes all created files + directory when -1 is given

DIRNAME=test-players

if [ "$#" -ne 1 ]; then
    echo "Illegal number of parameters";
    exit 1;
elif [ "$1" -eq -1 ]; then
    echo "Delete all test files";
    rm -r $DIRNAME;
    exit 0;
else

    mkdir -p $DIRNAME;

    for i in $(eval echo "{1..$1}")
    do
        #touch "$DIRNAME/file$i.test";
        cp "./players/advanced/main" "$DIRNAME/player$i.test";
    done

    echo "$i test files created";
    exit 0;
fi