#ifndef NODE_H
#define NODE_H

#include "skat.h"

typedef enum {
    LEAF,
} NodeType;

typedef struct {
    Token op;
    Node operand1;
} UnaryOp;

typedef struct {
    Token op;
    Node operand1;
} UnaryOp;

typedef struct {
    Token op;
    Node operand1;
    Node operand2;
} BinaryOp;

typedef struct {
    Node retType;
    LinkedArray body;
    Token name;
} Determine;

typedef struct {
    Node type;
    size_t len;
} Array;

typedef union {
    UnaryOp unaryOp;
    BinaryOp binaryOp;
    Determine determine;
} NodeValue;

typedef struct {
    NodeValue value;
    NodeType type;
} Node;

#endif