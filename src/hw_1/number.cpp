#include "number.hpp"

//helpful functions

int* resize(int* s, int& capacity) {
    int new_capacity = capacity * 2;
    int* d = new int[new_capacity];

    for (int i = 0; i < capacity; i++){
        d[i] = s[i];
    }

    delete[] s;
    capacity = new_capacity;
    return d;
}

int *copy(int *current, int *to_copy, int size){

    for (int i = 0; i < size; i++){
        current[i] = to_copy[i];
    }

    return current;

}

int calculate_number(int *dividers, int size){
    int result = 1;
    for (int i = 0; i < size; i++){
        result *= dividers[i];
    }
    return result;
}

//helpful functions

//contructors and desctrcutors

PositiveNumber::PositiveNumber(int value, bool sorted)
    : number(value),
      dividers_(nullptr),
      size(0),
      capacity(10),
      sorted(sorted) {
    dividers_ = new int[capacity];

    for (int i = 2; i * i <= value; i++) {
        if (value % i == 0){
            while (value % i == 0){
                if (size >= capacity){
                    dividers_ = resize(dividers_, capacity);
                }
                dividers_[size] = i;
                size++;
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

    number = other.number;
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
    (*this) = PositiveNumber(value, sorted);
}

void PositiveNumber::change(int x, int y){
    if (sorted == true){
        for (int i = 0; i < size; i++){
            if (dividers_[i] == x){
                dividers_[i] = y;
            }
            if (dividers_[i] > x){
                break;
            }
        }
    }
    else{
        for (int i = 0; i < size; i++){
            if (dividers_[i] == x){
                dividers_[i] = y;
            }
         }
    }

    number = calculate_number(dividers_, size);


}

int PositiveNumber::NOD(const PositiveNumber& other){

}
