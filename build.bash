g++ -c main.cpp
g++ main.o -o ball-app -lsfml-graphics -lsfml-window -lsfml-system
rm main.o
./ball-app
