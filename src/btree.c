#include <stdio.h>
#include <stdlib.h>
#include "../include/btree.h"

//create a new B-TREE node
BTreeNode* createNode(int leaf) {
  BTreeNode* node= malloc(sizeof(BTreeNode));
  if (node == NULL) {
    return NULL;
  }
  node->n = 0;
  node->leaf = leaf;
  for (int i = 0; i < MAX_CHILDREN; i++) {
    node->children[i] = NULL;
  }
  return node;
}
//Search for a key
BTreeNode* search(BTreeNode* root, int key) {
    if (root == NULL) {
        return NULL;
    }

    int i = 0;

    while (i < root->n && key > root->keys[i]) {
        i++;
    }

    if (i < root->n && key == root->keys[i]) {
        return root;
    }

    if (root->leaf) {
        return NULL;
    }

    return search(root->children[i], key);
}

//display the B-TREE
void display(BTreeNode* root) {
  if(root == NULL) {
    return;
  }
  int i;
  for (i=0; i<root->n; i++) {
    if(!root->leaf) {
      display(root->children[i]);
    }
    printf("%d ", root->keys[i]);
  }
  if (!root->leaf) {
    display(root->children[i]);
  }
}
//insertion dans B-tree

void splitChild(BTreeNode* parent, int index,
                BTreeNode* fullChild) {

    BTreeNode* newChild = createNode(fullChild->leaf);

    if (newChild == NULL) return;

    newChild->n = T - 1;

    for (int j = 0; j < T - 1; j++) {
        newChild->keys[j] = fullChild->keys[j + T];
    }

    if (!fullChild->leaf) {
        for (int j = 0; j < T; j++) {
            newChild->children[j] =
                fullChild->children[j + T];
            fullChild->children[j + T] = NULL;//cela evite que les deux noeuds pointent vers les meme enfants
        }
    }

    fullChild->n = T - 1;

    //on decale les ptrs des enfants vers la droite pour creer une place pr le nv node
    for (int j = parent->n; j >= index + 1; j--) {
        parent->children[j + 1] =
            parent->children[j];
    }

    parent->children[index + 1] = newChild;

    for (int j = parent->n - 1; j >= index; j--) {
        parent->keys[j + 1] = parent->keys[j];
    }

    parent->keys[index] = fullChild->keys[T - 1];//cle mediane vers parent
    parent->n++;
}

void insertNonFull(BTreeNode* node, int key) {

    int i = node->n - 1;//sans ecraser les valeurs

    if (node->leaf) {
        //bonne position pr new cle
        while (i >= 0 && key < node->keys[i]) {
            node->keys[i + 1] = node->keys[i];
            i--;
        }

        node->keys[i + 1] = key;
        node->n++;
    }
    else {
        //cherche le bon enfant
        while (i >= 0 && key < node->keys[i]) {
            i--;
        }

        i++;

        if (node->children[i]->n == MAX_KEYS) {
            splitChild(node, i, node->children[i]);

            if (key > node->keys[i]) {
                i++;
            }
        }

        insertNonFull(node->children[i], key);
    }
}

void insert(BTreeNode** root, int key) {

    if (*root == NULL) {
        *root = createNode(1);

        if (*root == NULL) return;

        (*root)->keys[0] = key;
        (*root)->n = 1;
        return;
    }

    if (search(*root, key) != NULL) {
        printf("Duplicate key: %d\n", key);
        return;
    }

    if ((*root)->n == MAX_KEYS) {

        BTreeNode* newRoot = createNode(0);

        if (newRoot == NULL) return;//verification de creation

        newRoot->children[0] = *root;

        splitChild(newRoot, 0, *root);

        int i = 0;
        //On compare la clé à insérer avec la clé médiane de la nouvelle racine.
        if (key > newRoot->keys[0]) {
            i++;
        }

        insertNonFull(newRoot->children[i], key);

        *root = newRoot;
    }
    else {
        insertNonFull(*root, key);
    }
}

// delete

// Get the largest key in a subtree
static int getPredecessor(BTreeNode* node) {
    while (!node->leaf) {
        node = node->children[node->n];
    }

    return node->keys[node->n - 1];
}

// Get the smallest key in a subtree
static int getSuccessor(BTreeNode* node) {
    while (!node->leaf) {
        node = node->children[0];
    }

    return node->keys[0];
}

// Remove a key from a leaf node
static void removeFromLeaf(BTreeNode* node, int index) {
    for (int i = index + 1; i < node->n; i++) {
        node->keys[i - 1] = node->keys[i];
    }

    node->n--;
}

// Borrow a key from the previous sibling
static void borrowFromPrevious(
    BTreeNode* parent, int index) {

    BTreeNode* child = parent->children[index];
    BTreeNode* sibling = parent->children[index - 1];

    for (int i = child->n - 1; i >= 0; i--) {
        child->keys[i + 1] = child->keys[i];
    }

    if (!child->leaf) {
        for (int i = child->n; i >= 0; i--) {
            child->children[i + 1] =
                child->children[i];
        }

        child->children[0] =
            sibling->children[sibling->n];

        sibling->children[sibling->n] = NULL;
    }

    child->keys[0] = parent->keys[index - 1];

    parent->keys[index - 1] =
        sibling->keys[sibling->n - 1];

    child->n++;
    sibling->n--;
}

// Borrow a key from the next sibling
static void borrowFromNext(
    BTreeNode* parent, int index) {

    BTreeNode* child = parent->children[index];
    BTreeNode* sibling = parent->children[index + 1];

    child->keys[child->n] = parent->keys[index];

    if (!child->leaf) {
        child->children[child->n + 1] =
            sibling->children[0];
    }

    parent->keys[index] = sibling->keys[0];

    for (int i = 1; i < sibling->n; i++) {
        sibling->keys[i - 1] = sibling->keys[i];
    }

    if (!sibling->leaf) {
        for (int i = 1; i <= sibling->n; i++) {
            sibling->children[i - 1] =
                sibling->children[i];
        }

        sibling->children[sibling->n] = NULL;
    }

    child->n++;
    sibling->n--;
}

// Merge a child with its next sibling
static void mergeNodes(
    BTreeNode* parent, int index) {

    BTreeNode* child = parent->children[index];
    BTreeNode* sibling = parent->children[index + 1];

    child->keys[T - 1] = parent->keys[index];

    for (int i = 0; i < sibling->n; i++) {
        child->keys[i + T] = sibling->keys[i];
    }

    if (!child->leaf) {
        for (int i = 0; i <= sibling->n; i++) {
            child->children[i + T] =
                sibling->children[i];

            sibling->children[i] = NULL;
        }
    }

    child->n += sibling->n + 1;

    for (int i = index + 1; i < parent->n; i++) {
        parent->keys[i - 1] = parent->keys[i];
    }

    for (int i = index + 2; i <= parent->n; i++) {
        parent->children[i - 1] =
            parent->children[i];
    }

    parent->children[parent->n] = NULL;
    parent->n--;

    free(sibling);
}

// Ensure that a child has enough keys before deletion
static void fillChild(
    BTreeNode* parent, int index) {

    if (index > 0 &&
        parent->children[index - 1]->n >= T) {

        borrowFromPrevious(parent, index);
    }
    else if (index < parent->n &&
             parent->children[index + 1]->n >= T) {

        borrowFromNext(parent, index);
    }
    else {
        if (index < parent->n) {
            mergeNodes(parent, index);
        }
        else {
            mergeNodes(parent, index - 1);
        }
    }
}

// Delete a key from an internal node
static void deleteFromNode(BTreeNode* node, int key);
static void removeFromInternal(
    BTreeNode* node, int index) {

    int key = node->keys[index];

    if (node->children[index]->n >= T) {

        int predecessor =
            getPredecessor(node->children[index]);

        node->keys[index] = predecessor;

        deleteFromNode(node->children[index],
                       predecessor);
    }
    else if (node->children[index + 1]->n >= T) {

        int successor =
            getSuccessor(node->children[index + 1]);

        node->keys[index] = successor;

        deleteFromNode(node->children[index + 1],
                       successor);
    }
    else {
        mergeNodes(node, index);

        deleteFromNode(node->children[index], key);
    }
}

// Main recursive deletion function
static void deleteFromNode(
    BTreeNode* node, int key) {

    int index = 0;

    while (index < node->n &&
           node->keys[index] < key) {
        index++;
    }

    if (index < node->n &&
        node->keys[index] == key) {

        if (node->leaf) {
            removeFromLeaf(node, index);
        }
        else {
            removeFromInternal(node, index);
        }
    }
    else {

        if (node->leaf) {
            printf("Key %d not found!\n", key);
            return;
        }

        int wasLastChild = (index == node->n);

        if (node->children[index]->n < T) {
            fillChild(node, index);
        }

        if (wasLastChild && index > node->n) {
            deleteFromNode(node->children[index - 1],
                           key);
        }
        else {
            deleteFromNode(node->children[index], key);
        }
    }
}

// Public deletion function
void deletekey(BTreeNode** root, int key){

    if (root == NULL || *root == NULL) {
        printf("Tree is empty!\n");
        return;
    }

    if (search(*root, key) == NULL) {
        printf("Key %d not found!\n", key);
        return;
    }

    deleteFromNode(*root, key);

    // Update the root if it becomes empty
    if ((*root)->n == 0) {

        BTreeNode* oldRoot = *root;

        if (oldRoot->leaf) {
            *root = NULL;
        }
        else {
            *root = oldRoot->children[0];
            oldRoot->children[0] = NULL;
        }

        free(oldRoot);
    }

    printf("Key %d deleted successfully!\n", key);
}

//free memory

void freeBtree(BTreeNode* root){
    if(root == NULL){
        return;
    }
    if(!root->leaf){
        for(int i = 0; i <= root->n; i++){
            freeBtree(root->children[i]);
        }
    }
    free(root);
}
