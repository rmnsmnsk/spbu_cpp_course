#pragma once

class PositiveNumber {

private:
    int number;
    int *dividers_;
    int size;
    int capacity;
    bool sorted = true;

public:

    PositiveNumber(int value, bool sorted); //usual contructor
    PositiveNumber(const PositiveNumber& other); //constructor of copying
    PositiveNumber& operator=(const PositiveNumber& other);
    ~PositiveNumber();
    int NOK(const PositiveNumber& other);
    int NOD(const PositiveNumber& other);
    void reinacilization(int value, bool sorted);
    bool get_flag();
    void change(int x, int y);

};