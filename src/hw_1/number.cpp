#include "number.hpp"
#include <math.h>

//helpful functions

int *resize(int *s, int capacity){
    int* d = new int[capacity * 2];

    for (int i = 0; i < capacity; i++){
        d[i] = s[i];
    }

    delete[] s;
    return d;
}

int *copy(int *current, int *to_copy, int size){

    for (int i = 0; i < size; i++){
        current[i] = to_copy[i];
    }

    return current;

}

//helpful functions

//contructors and desctrcutors

PositiveNumber::PositiveNumber(int value, bool sorted){

    int capacity = 10;
    int size = 0;
    int *dividers_ = new int[capacity];
    int number = value;

    for (int i = 2; i < sqrt(value); i++){
        if (value % i == 0){
            while (value % i == 0){
                if (size >= capacity){
                    dividers_ = resize(dividers_, capacity);
                }
                dividers_[size] = i;
                size++;
                capacity *= 2;
                value /= i;
            }
        }
    }

    if (value != 1){
        if (size >= capacity){
            dividers_ = resize(dividers_, capacity);
        }
        dividers_[size++] = value;
    }

    this -> capacity = capacity;
    this -> size = size;
    this -> dividers_ = dividers_;
}

PositiveNumber::PositiveNumber(const PositiveNumber& other){
    number = other.number;
    size = other.size;
    capacity = other.capacity;
    sorted = other.sorted;
    int *dividers = new int[capacity];
    dividers = copy(dividers, other.dividers_, other.size);
    dividers_ = dividers;


}

PositiveNumber& PositiveNumber::operator=(const PositiveNumber& other){

    if (this == &other){
        return *this;
    }

    delete[] dividers_;

    size = other.size;
    capacity = other.capacity;
    sorted = other.sorted;
    int *dividers = new int[capacity];
    dividers = copy(dividers, other.dividers_, other.size);
    dividers_ = dividers;

    return *this;

}

PositiveNumber::~PositiveNumber(){
    delete[] dividers_;
}

//contructors and desctrcutors

bool PositiveNumber::get_flag(){
    return sorted;
}

void PositiveNumber::reinacilization(int value, bool sorted){
    delete[] dividers_;
    (*this) = PositiveNumber(value, sorted);
}

void PositiveNumber::change(int x, int y){
    if (sorted == true){
        for (int i = 0; i < size; i++){
            if (dividers_[i] = x){
                dividers_[i] = y;
            }
            if (dividers_[i] > x){
                break;
            }
        }
    }
    else{
        for (int i = 0; i < size; i++){
            if (dividers_[i] = x){
                dividers_[i] = y;
            }
         }
    }
}