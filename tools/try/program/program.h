// The program that tools/ltcg.py builds: five files that call each other, so that /LTCG has something to do across them.
#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

struct Shape {
    virtual ~Shape() {}
    virtual double area() const = 0;
    virtual int id() const { return 0; }
};

struct Node {
    int key;
    double weight;
    Node *left, *right;
};

extern int g_calls;

Shape *make(int kind, double a, double b);
unsigned hash(const void *data, size_t size, unsigned seed);
int classify(int c);
double kernel(float *a, const float *b, int n, float scale);
long long mix(long long a, long long b, int kind, int unused);
Node *insert(Node *node, int key, double weight);
double walk(const Node *node, int depth);
int guarded(int v);
int seh(int *p);
void sort_unique(std::vector<std::string> &v);
unsigned bits(unsigned long long v);
