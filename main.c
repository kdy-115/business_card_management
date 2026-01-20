#include "main.h"

// 콘솔 설정 세팅 (크기, 전체화면 등) 
void setConsole() {
    // 콘솔 사이즈 조절 및 타이틀 설정
    system("mode con: cols=93 lines=35");
    system("title Business Card Management System");

    // 커서 사이즈 조절 및 숨기기
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO ConsoleCursor;

    ConsoleCursor.bVisible = 1; // 0: 커서X, 1: 커서O 
    ConsoleCursor.dwSize = 1;
    SetConsoleCursorInfo(consoleHandle, &ConsoleCursor);

    // 콘솔 창 크기 변경 방지 (마우스로 조절 불가능)
    HWND consoleWindow = GetConsoleWindow();
    SetWindowLong(consoleWindow, GWL_STYLE, GetWindowLong(consoleWindow, GWL_STYLE) & ~WS_SIZEBOX);

    // 전체화면 기능 방지
    LONG_PTR style = GetWindowLongPtr(consoleWindow, GWL_STYLE);
    style &= ~WS_MAXIMIZEBOX;
    SetWindowLongPtr(consoleWindow, GWL_STYLE, style);
}

// 스택 관련 함수
void push(StackNode** top, UserInfo data) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("메모리 할당 실패\n");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = *top;
    *top = newNode;
}

void pop(StackNode** top) {
    if (*top == NULL) {
        printf("스택이 비어있음\n");
        return;
    }
    StackNode* temp = *top;
    *top = (*top)->next;
    free(temp);
}

// 이진 탐색 트리 관련 함수
BusinessCardNode* insertCard(BusinessCardNode* root, StackNode* user, char name[50], char company[50], char tel[15], char email[50]) {
    if (root == NULL) {
        BusinessCardNode* newNode = (BusinessCardNode*)malloc(sizeof(BusinessCardNode));
        if (newNode == NULL) {
            printf("메모리 할당 실패\n");
            exit(EXIT_FAILURE);
        }

        strcpy_s(newNode->name, sizeof(newNode->name), name);
        strcpy_s(newNode->company, sizeof(newNode->company), company);
        strcpy_s(newNode->tel, sizeof(newNode->tel), tel);
        strcpy_s(newNode->email, sizeof(newNode->email), email);

        // 사용자 정보와 연결
        newNode->user = user;

        newNode->left = newNode->right = NULL;
        return newNode;
    }

    if (strcmp(name, root->name) < 0) {
        root->left = insertCard(root->left, user, name, company, tel, email);
    }
    else if (strcmp(name, root->name) > 0) {
        root->right = insertCard(root->right, user, name, company, tel, email);
    }

    return root;
}

BusinessCardNode* searchCard(BusinessCardNode* root, char name[50]) {
    if (root == NULL || strcmp(root->name, name) == 0) {
        return root;
    }

    if (strcmp(name, root->name) < 0) {
        return searchCard(root->left, name);
    }

    return searchCard(root->right, name);
}

// 로그인 함수
StackNode* login(StackNode* userStack) {
    char name[50];
    char tel[15];
    printf("이름을 입력하세요 : ");
    scanf_s("%s", name, (unsigned)_countof(name));
    printf("휴대폰 번호를 입력하세요 : ");
    scanf_s("%s", tel, (unsigned)_countof(tel));

    StackNode* currentUser = userStack;
    while (currentUser != NULL) {
        if (strcmp(currentUser->data.name, name) == 0 && strcmp(currentUser->data.tel, tel) == 0) {
            printSuccessful();
            return currentUser;
        }
        currentUser = currentUser->next;
    }

    printLoginFail();
    return NULL;
}

// 회원가입 함수
StackNode* registerUser(StackNode* userStack) {
    UserInfo newUser;
    printf("이름을 입력하세요 : ");
    scanf_s("%s", newUser.name, (unsigned)_countof(newUser.name));
    printf("휴대폰 번호를 입력하세요 : ");
    scanf_s("%s", newUser.tel, (unsigned)_countof(newUser.tel));
    printf("이메일을 입력하세요 : ");
    scanf_s("%s", newUser.email, (unsigned)_countof(newUser.email));
    printf("회사를 입력하세요 : ");
    scanf_s("%s", newUser.company, (unsigned)_countof(newUser.company));

    push(&userStack, newUser);
    printSuccessful();

    return userStack;
}

// 명함 등록 함수
BusinessCardNode* registerBusinessCard(BusinessCardNode* cardTree, StackNode* currentUser) {
    system("cls");
    char name[50];
    char tel[15];
    char email[50];
    char company[50];

    printf("[ 새로운 명함 등록 ]\n");
    printf("이름 : ");
    scanf_s("%s", name, (unsigned)_countof(name));
    printf("전화번호 : ");
    scanf_s("%s", tel, (unsigned)_countof(tel));
    printf("이메일 : ");
    scanf_s("%s", email, (unsigned)_countof(email));
    printf("회사 : ");
    scanf_s("%s", company, (unsigned)_countof(company));

    // 새로운 명함을 이진 탐색 트리에 등록
    cardTree = insertCard(cardTree, currentUser, name, company, tel, email);

    printSuccessful();
    return cardTree;
}

// 중위 순회를 사용한 명함 목록 출력
void inOrderTraversal(BusinessCardNode* root, char userName[50]) {
    if (root != NULL) {
        inOrderTraversal(root->left, userName);

        // 현재 노드가 현재 로그인한 사용자의 명함이라면 출력
        if (strcmp(root->user->data.name, userName) == 0) {
            printf("이름 : %s, 회사 : %s\n", root->name, root->company);
        }

        inOrderTraversal(root->right, userName);
    }
}

// 명함 상세 조회 및 수정, 삭제 메뉴
void menuBusinessCardDetails(BusinessCardNode* cardTree, StackNode* currentUser) {
    char targetName[50];
    printf("검색할 명함의 이름 입력 : ");
    scanf_s("%s", targetName, (unsigned)_countof(targetName));

    // 명함 상세 조회
    BusinessCardNode* targetCard = searchCard(cardTree, targetName);
    if (targetCard != NULL && strcmp(targetCard->user->data.name, currentUser->data.name) == 0) {
        printf("이름 : %s \n회사 : %s \n전화번호 : %s \n이메일 : %s\n", targetCard->name, targetCard->company, targetCard->tel, targetCard->email);

        int menuChoice;
        printf("\n--- 명함 메뉴 ---\n");
        printf("1. 명함 수정\n");
        printf("2. 명함 삭제\n");
        printf("3. 메뉴로 돌아가기\n");
        printf("메뉴를 선택하세요 : ");
        scanf_s("%d", &menuChoice);

        switch (menuChoice) {
        case 1:
            // 명함 수정
            editBusinessCard(targetCard);
            break;
        case 2:
            // 명함 삭제
            cardTree = deleteBusinessCard(cardTree, targetCard);
            break;
        case 3:
            // 메뉴로 돌아감
            break;
        default:
            printf("\n메뉴에 있는 번호만 선택해주세요.\n");
            system("pause");
        }
    }
    else {
        printf("검색 실패\n이름을 다시 확인하세요.\n");
    }
}

// 명함 조회 함수
void viewBusinessCards(BusinessCardNode* cardTree, StackNode* currentUser) {
    system("cls");

    if (currentUser == NULL) {
        printLoginFail();
        return;
    }

    printf("[%s]님의 명함\n", currentUser->data.name);
    inOrderTraversal(cardTree, currentUser->data.name);

    int menuChoice;
    printf("\n--- 명함 메뉴 ---\n");
    printf("1. 명함 자세히 보기\n");
    printf("2. 메뉴로 돌아가기\n");
    printf("메뉴를 선택하세요 : ");
    scanf_s("%d", &menuChoice);

    switch (menuChoice) {
    case 1:
        menuBusinessCardDetails(cardTree, currentUser);
        break;
    case 2:
        // 메뉴로 돌아감
        break;
    default:
        printf("\n메뉴에 있는 번호만 선택해주세요.\n");
        system("pause");
    }
}

// 명함 수정 함수
void editBusinessCard(BusinessCardNode* cardNode) {
    printf("[%s] 명함 수정\n", cardNode->name);

    char newName[50];
    char newCompany[50];
    char newTel[15];
    char newEmail[50];

    // 이름 수정
    printf("새로운 이름 입력 (이름 유지 시 공백): ");
    getchar();
    fgets(newName, sizeof(newName), stdin);
    if (newName[0] != '\n') {
        newName[strcspn(newName, "\n")] = '\0';
        strcpy_s(cardNode->name, sizeof(cardNode->name), newName);
    }

    // 회사명 수정
    printf("새로운 회사 입력 (회사 유지 시 공백): ");
    fgets(newCompany, sizeof(newCompany), stdin);
    if (newCompany[0] != '\n') {
        newCompany[strcspn(newCompany, "\n")] = '\0';
        strcpy_s(cardNode->company, sizeof(cardNode->company), newCompany);
    }

    // 전화번호 수정
    printf("새로운 전화번호 입력 (전화번호 유지 시 공백): ");
    fgets(newTel, sizeof(newTel), stdin);
    if (newTel[0] != '\n') {
        newTel[strcspn(newTel, "\n")] = '\0';
        strcpy_s(cardNode->tel, sizeof(cardNode->tel), newTel);
    }

    // 이메일 수정
    printf("새로운 이메일 입력 (이메일 유지 시 공백): ");
    fgets(newEmail, sizeof(newEmail), stdin);
    if (newEmail[0] != '\n') {
        newEmail[strcspn(newEmail, "\n")] = '\0';
        strcpy_s(cardNode->email, sizeof(cardNode->email), newEmail);
    }

    printSuccessful();
}

// 명함 삭제 함수 부분
// 사용자의 명함 목록에서 특정 명함 삭제
BusinessCardNode* deleteBusinessCard(BusinessCardNode* root, BusinessCardNode* targetCard) {
    if (root == NULL) {
        return root;
    }

    // 명함이 현재 노드보다 왼쪽에 있는 경우
    if (strcmp(targetCard->name, root->name) < 0) {
        root->left = deleteBusinessCard(root->left, targetCard);
    }
    // 명함이 현재 노드보다 오른쪽에 있는 경우
    else if (strcmp(targetCard->name, root->name) > 0) {
        root->right = deleteBusinessCard(root->right, targetCard);
    }
    // 명함을 찾은 경우
    else {
        // 자식이 없거나 한 개인 경우
        if (root->left == NULL) {
            BusinessCardNode* temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            BusinessCardNode* temp = root->left;
            free(root);
            return temp;
        }

        // 두 개의 자식이 있는 경우
        // 오른쪽 서브트리에서 가장 작은 값을 찾아서 현재 노드로 복사
        BusinessCardNode* temp = findMinNode(root->right);
        strcpy_s(root->name, sizeof(root->name), temp->name);
        strcpy_s(root->company, sizeof(root->company), temp->company);
        strcpy_s(root->tel, sizeof(root->tel), temp->tel);
        strcpy_s(root->email, sizeof(root->email), temp->email);
        root->user = temp->user;

        // 오른쪽 서브트리에서 가장 작은 값을 가진 노드를 삭제
        root->right = deleteBusinessCard(root->right, temp);
    }

    return root;
}

// 노드 삭제 함수
BusinessCardNode* deleteNode(BusinessCardNode* root) {
    if (root == NULL) {
        return root;
    }

    // 찾은 노드의 자식이 하나 이상인 경우
    if (root->left == NULL) {
        BusinessCardNode* temp = root->right;
        free(root);
        return temp;
    }
    else if (root->right == NULL) {
        BusinessCardNode* temp = root->left;
        free(root);
        return temp;
    }

    // 찾은 노드의 자식이 둘 다 있는 경우
    BusinessCardNode* temp = findMinNode(root->right);
    strcpy_s(root->name, sizeof(root->name), temp->name);
    strcpy_s(root->company, sizeof(root->company), temp->company);
    strcpy_s(root->tel, sizeof(root->tel), temp->tel);
    strcpy_s(root->email, sizeof(root->email), temp->email);

    // 오른쪽 서브트리에서 복사한 노드 삭제
    root->right = deleteNode(root->right);

    return root;
}

// 가장 작은 노드 찾기
BusinessCardNode* findMinNode(BusinessCardNode* node) {
    BusinessCardNode* current = node;
    while (current->left != NULL) {
        current = current->left;
    }
    return current;
}

// MAIN 출력
void printMenu() {
    system("cls");
    printf(".........##.....##....###....####.##....##....##.....##.########.##....##.##.....##.........\n");
    printf(".........###...###...##.##....##..###...##....###...###.##.......###...##.##.....##.........\n");
    printf(".........####.####..##...##...##..####..##....####.####.##.......####..##.##.....##.........\n");
    printf(".........##.###.##.##.....##..##..##.##.##....##.###.##.######...##.##.##.##.....##.........\n");
    printf(".........##.....##.#########..##..##..####....##.....##.##.......##..####.##.....##.........\n");
    printf(".........##.....##.##.....##..##..##...###....##.....##.##.......##...###.##.....##.........\n");
    printf(".........##.....##.##.....##.####.##....##....##.....##.########.##....##..#######..........\n");
}

// LOGIN 출력
void printLogin() {
    system("cls");
    printf(".........................##........#######...######...####.##....##.........................\n");
    printf(".........................##.......##.....##.##....##...##..###...##.........................\n");
    printf(".........................##.......##.....##.##.........##..####..##.........................\n");
    printf(".........................##.......##.....##.##...####..##..##.##.##.........................\n");
    printf(".........................##.......##.....##.##....##...##..##..####.........................\n");
    printf(".........................##.......##.....##.##....##...##..##...###.........................\n");
    printf(".........................########..#######...######...####.##....##.........................\n\n");
}

// REGISTER 출력
void printRegister() {
    system("cls");
    printf("...........########..########..######...####..######..########.########.########............\n");
    printf("...........##.....##.##.......##....##...##..##....##....##....##.......##.....##...........\n");
    printf("...........##.....##.##.......##.........##..##..........##....##.......##.....##...........\n");
    printf("...........########..######...##...####..##...######.....##....######...########............\n");
    printf("...........##...##...##.......##....##...##........##....##....##.......##...##.............\n");
    printf("...........##....##..##.......##....##...##..##....##....##....##.......##....##............\n");
    printf("...........##.....##.########..######...####..######.....##....########.##.....##...........\n\n");
}

// SUCCESSFUL 출력
void printSuccessful() {
    system("cls");
    printf("..######..##.....##..######...######..########..######...######..########.##.....##.##......\n");
    printf(".##....##.##.....##.##....##.##....##.##.......##....##.##....##.##.......##.....##.##......\n");
    printf(".##.......##.....##.##.......##.......##.......##.......##.......##.......##.....##.##......\n");
    printf("..######..##.....##.##.......##.......######....######...######..######...##.....##.##......\n");
    printf(".......##.##.....##.##.......##.......##.............##.......##.##.......##.....##.##......\n");
    printf(".##....##.##.....##.##....##.##....##.##.......##....##.##....##.##.......##.....##.##......\n");
    printf("..######...#######...######...######..########..######...######..##........#######..########\n\n");
    system("pause");
}

// LOGIN FAIL 출력
void printLoginFail() {
    system("cls");
    printf("........##........#######...######...####.##....##....########....###....####.##............\n");
    printf("........##.......##.....##.##....##...##..###...##....##.........##.##....##..##............\n");
    printf("........##.......##.....##.##.........##..####..##....##........##...##...##..##............\n");
    printf("........##.......##.....##.##...####..##..##.##.##....######...##.....##..##..##............\n");
    printf("........##.......##.....##.##....##...##..##..####....##.......#########..##..##............\n");
    printf("........##.......##.....##.##....##...##..##...###....##.......##.....##..##..##............\n");
    printf("........########..#######...######...####.##....##....##.......##.....##.####.########......\n\n");
    system("pause");
}

int main() {
    setConsole();

    BusinessCardNode* cardTree = NULL;
    StackNode* userStack = NULL;
    StackNode* currentUser = NULL;

    int choice;
    do {
        printMenu();
        printf("\n1. 로그인\n");
        printf("2. 회원가입\n");
        printf("3. 명함 등록\n");
        printf("4. 명함 조회\n");
        printf("5. 로그아웃 및 종료\n");
        printf("메뉴를 선택하세요 >> ");
        scanf_s("%d", &choice);

        switch (choice) {
        case 1:
            printLogin();
            currentUser = login(userStack);
            break;
        case 2:
            printRegister();
            userStack = registerUser(userStack);
            break;
        case 3:
            if (currentUser != NULL) {
                cardTree = registerBusinessCard(cardTree, currentUser);
            }
            else {
                printf("\n로그인을 먼저 해주세요.\n");
                system("pause");
            }
            break;
        case 4:
            if (currentUser != NULL) {
                viewBusinessCards(cardTree, currentUser);
            }
            else {
                printf("\n로그인을 먼저 해주세요.\n");
                system("pause");
            }
            break;
        case 5:
            currentUser = NULL;  // 로그아웃
            break;
        default:
            printf("\n메뉴에 있는 번호만 선택해주세요.\n");
            system("pause");
        }

    } while (choice != 5);

    // 메모리 정리 코드 추가

    return 0;
}
