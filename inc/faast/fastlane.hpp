#pragma once

#include <cmath>
#include <thread>
#include <chrono>  
#include <string>         

#define __FL 26.12
bool Init() {
    std::string __CPP_VER;
    __CPP_VER = __cplusplus;
    __CPP_VER.pop_back();
    __CPP_VER.pop_back();
    __CPP_VER.pop_back();
    __CPP_VER.pop_back();
}
namespace FL {
    //math
    bool approxEven(auto n, auto nu) { //if number is even (all types)
        int nI = n * 100;
        int nuI = nu * 100;
        return (nI % nuI == 0);
    } bool approxEqual(auto n, auto nu) { //if number is even (all types)
        int nI = n * 100;
        int nuI = nu * 100;
        return (nI == nuI);
    } bool isNumber(auto a) {
        return (!a == FP_NAN);
    } bool isInfinite(auto a) {
        return (a == FP_INFINITE);
    }

    //time
    void waitMilisec(int T) { //in miliseconds
        std::this_thread::sleep_for(std::chrono::milliseconds(T));
    } void waitNanosec(int T) { //in nanosecconds
        std::this_thread::sleep_for(std::chrono::nanoseconds(T));
    } void waitSec(int T) { //in seconds
        std::this_thread::sleep_for(std::chrono::seconds(T));
    } void waitMin(int T) { //in minutes
        std::this_thread::sleep_for(std::chrono::minutes(T));
    } void waitMicrosec(int T) { //in microsecconds
        std::this_thread::sleep_for(std::chrono::microseconds(T));
    } void waitHours(int T) { //in hours
        std::this_thread::sleep_for(std::chrono::hours(T)); //windows can detekt game crashing
    } void waitDays(int T) { //in days
        std::this_thread::sleep_for(std::chrono::days(T)); //windows can detekt game crashing
    }


    //filesystem






}
