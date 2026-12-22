## Command for building the file on linux



### To build for Windows (Must have MinGW installed)
```
g++ food.cpp Game.cpp GridGraph.cpp main.cpp my_deque.cpp snake.cpp -O3 -std=c++17 -I./include -Wall -L./lib/windows -lraylib -lopengl32 -lgdi32 -lwinmm -static -o main.exe
```
### To build for linux
```
g++ food.cpp Game.cpp GridGraph.cpp main.cpp my_deque.cpp snake.cpp -O3 -std=c++17 -I./include -Wall -L./lib/linux -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o main


```


### To build for all platforms
```
make build all

```
