1️⃣ Build the project (clean + compile)

    make

Equivalent to:

    rm -rf build CMakeCache.txt CMakeFiles
    mkdir build && cd build
    cmake .. -DCMAKE_PREFIX_PATH=/home/r/Qt/6.8.1/gcc_64/lib/cmake/Qt6
    cmake --build .

2️⃣ Rebuild without cleaning
    
    make build


3️⃣ Compile and run the program

    make run


4️⃣ Clean previous builds
    
    make clean