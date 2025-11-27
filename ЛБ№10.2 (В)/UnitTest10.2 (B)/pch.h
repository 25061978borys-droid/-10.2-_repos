// pch.h: This is a precompiled header file.
// Files listed below are compiled only once, improving build performance for future builds.
// This also affects IntelliSense performance, including code completion and many code browsing features.
// However, files listed here are ALL re-compiled if any one of them is updated between builds.
// Do not add files here that you will be updating frequently as this negates the performance advantage.

#ifndef PCH_H
#define PCH_H
#pragma once
#include <string>
using namespace std;

enum Specialnist {
    KN, INF, ME, FI, TN
};

struct Student {
    string prizv;
    int kurs;
    Specialnist spec;
    int fiz;
    int mat;
    union { int prog; int chm; int ped; };
};

double Avg(const Student& s);
int Third(const Student& s);
bool Greater(const Student& a, const Student& b);
// add headers that you want to pre-compile here

#endif //PCH_H
