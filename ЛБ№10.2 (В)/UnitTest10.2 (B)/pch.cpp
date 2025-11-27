// pch.cpp: source file corresponding to the pre-compiled header

#include "pch.h"


double Avg(const Student& s) {
    return (s.fiz + s.mat + Third(s)) / 3.0;
}

int Third(const Student& s) {
    if (s.spec == KN) return s.prog;
    if (s.spec == INF) return s.chm;
    return s.ped;
}

bool Greater(const Student& a, const Student& b) {
    double A = Avg(a), B = Avg(b);
    if (A != B) return A > B;
    if (Third(a) != Third(b)) return Third(a) > Third(b);
    return a.prizv > b.prizv;
}

// When you are using pre-compiled headers, this source file is necessary for compilation to succeed.
