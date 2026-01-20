#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

// 사용자 정보 구조체
typedef struct {
    char name[50];
    char company[50];
    char tel[15];
    char email[50];
    // 추가적인 사용자 정보 필드들
} UserInfo;

// 스택 구조체
typedef struct {
    UserInfo data;
    struct StackNode* next;
} StackNode;

// 명함 구조체
typedef struct BusinessCardNode {
    char name[50];
    char company[50];
    char tel[15];
    char email[50];

    // 사용자 정보와 연결된 포인터
    StackNode* user;
    struct BusinessCardNode* left;
    struct BusinessCardNode* right;
} BusinessCardNode;

// 함수
void setConsole();
void push(StackNode** top, UserInfo data);
void pop(StackNode** top);
BusinessCardNode* insertCard(BusinessCardNode* root, StackNode* user, char name[50], char company[50], char tel[15], char email[50]);
BusinessCardNode* searchCard(BusinessCardNode* root, char name[50]);
StackNode* login(StackNode* userStack);
StackNode* registerUser(StackNode* userStack);
BusinessCardNode* registerBusinessCard(BusinessCardNode* cardTree, StackNode* currentUser);
void inOrderTraversal(BusinessCardNode* root, char userName[50]);
void menuBusinessCardDetails(BusinessCardNode* cardTree, StackNode* currentUser);
void viewBusinessCards(BusinessCardNode* cardTree, StackNode* currentUser);
void editBusinessCard(BusinessCardNode* cardTree);
// 삭제 함수
BusinessCardNode* deleteBusinessCard(BusinessCardNode* root, BusinessCardNode* targetCard);
BusinessCardNode* deleteNode(BusinessCardNode* root);
BusinessCardNode* findMinNode(BusinessCardNode* node);

// 프린트 함수
void printMenu();
void printLogin();
void printRegister();
void printSuccessful();
void printLoginFail();