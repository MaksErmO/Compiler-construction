#ifndef Lab1H
#define Lab1H

#include <vcl.h>
#include <Grids.hpp>
#include <cstring>
#include <iostream>

struct Identifier {
    char name[50];
    int stackAddress;
    bool isNumber;
    Identifier* left;
    Identifier* right;

    Identifier(const char* n, int addr, bool isNum) {
        strncpy(name, n, 49);
        name[49] = '\0';
        stackAddress = addr;
        isNumber = isNum;
        left = right = nullptr;
    }
};

class SymbolTable {
private:
    Identifier* root;
    int count;

    Identifier* insertRecursive(Identifier* node, const char* name, int addr, bool isNum) {
        if (!node) {
            count++;
            return new Identifier(name, addr, isNum);
        }

        int cmp = strcmp(name, node->name);
        if (cmp < 0)
            node->left = insertRecursive(node->left, name, addr, isNum);
        else if (cmp > 0)
            node->right = insertRecursive(node->right, name, addr, isNum);
        return node;
    }

    int findRecursive(Identifier* node, const char* name) const {
        if (!node) return -1;

        int cmp = strcmp(name, node->name);
        if (cmp == 0)
            return node->stackAddress;
        else if (cmp < 0)
            return findRecursive(node->left, name);
        else
            return findRecursive(node->right, name);
    }

    bool isNumberRecursive(Identifier* node, const char* name) const {
        if (!node) return false;

        int cmp = strcmp(name, node->name);
        if (cmp == 0)
            return node->isNumber;
        else if (cmp < 0)
            return isNumberRecursive(node->left, name);
        else
            return isNumberRecursive(node->right, name);
    }

    void destroyTree(Identifier* node) {
        if (!node) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    void fillGridInorder(Identifier* node, TStringGrid* grid, int& row) const {
        if (!node) return;
        fillGridInorder(node->left, grid, row);
        row++;
        grid->Cells[0][row] = node->name;
        grid->Cells[1][row] = IntToStr(node->stackAddress);
        fillGridInorder(node->right, grid, row);
    }

public:
    SymbolTable() : root(nullptr), count(0) {}

    ~SymbolTable() {
        destroyTree(root);
    }

    void push_back(int addr, const char* name, bool isNumber = false) {
        root = insertRecursive(root, name, addr, isNumber);
    }

    int find(const char* name) const {
        return findRecursive(root, name);
    }

    bool isNumber(const char* name) const {
        return isNumberRecursive(root, name);
    }

    void clear() {
        destroyTree(root);
        root = nullptr;
        count = 0;
    }

    void fillGridAddresses(TStringGrid* grid) const {
        if (count > 0) {
            grid->RowCount = count + 1;
        } else {
            grid->RowCount = 2;
        }

        grid->ColCount = 2;
        grid->Cells[0][0] = "ID";
        grid->Cells[1][0] = "ADDRESS";

        int row = 0;
        fillGridInorder(root, grid, row);

        for (int i = row + 1; i < grid->RowCount; i++) {
            grid->Cells[0][i] = "";
            grid->Cells[1][i] = "";
        }
    }

    int len() const {
        return count;
    }
};

#endif
