#ifndef H_MY_DEQUE
#define H_MY_DEQUE
template <typename T>
class my_deque
{
public:
    my_deque(int limit = 10000);
    ~my_deque();

    T getFront();
    T getRear();
    void insertFront(T data);
    void deleteFront();

    void insertRear(T data);
    void deleteRear();

    // Overloading the [] operator for collision detection on snake later;
    T &operator[](const int i);

    // Public because need to be accessed outside;
    int counter = 0;//to count the current number of elements in the sanke body
    int maxSize;
    T *array;

private:
    int front = 0;
    int rear = 0;
};

#endif