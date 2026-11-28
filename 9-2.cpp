/* Copyright (C) 1999 Lucent Technologies */
/* From 'Programming Pearls' by Jon Bentley */
/* Converted to C++ */

#include <iostream>
#include <vector>
#include <cstdlib>

#define NODESIZE 8
#define NODEGROUP 1000

static int nodesleft = 0;
static char* freenode = nullptr;

void* pmalloc(size_t size) {
    if (size != NODESIZE) {
        return std::malloc(size);
    }
    if (nodesleft == 0) {
        freenode = static_cast<char*>(std::malloc(NODEGROUP * NODESIZE));
        nodesleft = NODEGROUP;
    }
    nodesleft--;
    void* p = static_cast<void*>(freenode);
    freenode += NODESIZE;
    return p;
}

struct Node {
    int val;
    Node* next;
};

static std::vector<Node*> bin;
static Node* sentinel = nullptr;
static int bins = 0;
static int bincnt = 0;
static int maxval = 0;

void initbins(int maxelms, int pmaxval) {
    bins = maxelms;
    maxval = pmaxval;

    bin.resize(bins);

    sentinel = static_cast<Node*>(pmalloc(sizeof(Node)));
    sentinel->val = maxval;
    sentinel->next = nullptr;

    for (int i = 0; i < bins; i++) {
        bin[i] = sentinel;
    }
    bincnt = 0;
}

Node* rinsert(Node* p, int t) {
    if (p->val < t) {
        p->next = rinsert(p->next, t);
    }
    else if (p->val > t) {
        Node* q = static_cast<Node*>(pmalloc(sizeof(Node)));
        q->val = t;
        q->next = p;
        p = q;
        bincnt++;
    }
    return p;
}

void insert(int t) {
    int i = t / (1 + maxval / bins);
    i = t / (1 + maxval / bins);
    bin[i] = rinsert(bin[i], t);
}

void report() {
    for (int i = 0; i < bins; i++) {
        for (Node* p = bin[i]; p != sentinel; p = p->next) {
        }
    }
}

int bigrand() {
    return RAND_MAX * std::rand() + std::rand();
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0] << " <m> <n>\n";
        return 1;
    }

    int m = std::atoi(argv[1]);
    int n = std::atoi(argv[2]);

    initbins(m, n);

    while (bincnt < m) {
        insert(bigrand() % n);
    }

    report();

    return 0;
}
