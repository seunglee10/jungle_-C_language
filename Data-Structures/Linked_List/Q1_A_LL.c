//////////////////////////////////////////////////////////////////////////////////

/* CE1007/CZ1007 Data Structures
Lab Test: Section A - Linked List Questions
Purpose: Implementing the required functions for Question 1 */

//////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

//////////////////////////////////////////////////////////////////////////////////

typedef struct _listnode
{
	int item;
	struct _listnode *next;
} ListNode; // You should not change the definition of ListNode

typedef struct _linkedlist
{
	int size;
	ListNode *head;
} LinkedList; // You should not change the definition of LinkedList

///////////////////////// function prototypes ////////////////////////////////////

// You should not change the prototype of this function
int insertSortedLL(LinkedList *ll, int item);

void printList(LinkedList *ll);
void removeAllItems(LinkedList *ll);
ListNode *findNode(LinkedList *ll, int index);
int insertNode(LinkedList *ll, int index, int value);
int removeNode(LinkedList *ll, int index);

//////////////////////////// main() //////////////////////////////////////////////

// 프로그램 전체 진행
// ll : 연결 리스트 전체
// c : 메뉴 선택 번호
// i : 사용자가 입력한 숫자
// j : 삽입 결과 인덱스

int main()
{
	LinkedList ll;
	int c, i, j;
	c = 1;

	// Initialize the linked list 1 as an empty linked list
	// 연결리스트 초기화
	// head도 없고, 노드 개수도 0개로 시작 즉, 빈 리스트로 시작
	ll.head = NULL;
	ll.size = 0;

	printf("1: Insert an integer to the sorted linked list:\n");
	printf("2: Print the index of the most recent input value:\n");
	printf("3: Print sorted linked list:\n");
	printf("0: Quit:");

	while (c != 0)
	{
		printf("\nPlease input your choice(1/2/3/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("Input an integer that you want to add to the linked list: ");
			scanf("%d", &i);
			j = insertSortedLL(&ll, i);
			printf("The resulting linked list is: ");
			printList(&ll);
			break;
		case 2:
			printf("The value %d was added at index %d\n", i, j);
			break;
		case 3:
			printf("The resulting sorted linked list is: ");
			printList(&ll);
			removeAllItems(&ll);
			break;
		case 0:
			removeAllItems(&ll);
			break;
		default:
			printf("Choice unknown;\n");
			break;
		}
	}
	return 0;
}

//////////////////////////////////////////////////////////////////////////////////

// 정렬 순서에 맞게 삽입 위치 결정
// item을 연결 리스트에 넣되 오름차순이 유지되도록, 중복이면 넣지 않고 삽입된 index를 반환
// LinkedList *ll = 삽입할 대상 리스트
// int item = 새로 넣고 싶은 값

int insertSortedLL(LinkedList *ll, int item)
/* add your code here */
{
	ListNode *cur;
	int index = 0;

	if (ll == NULL)
		return -1;

	cur = ll->head;

	while (cur != NULL)
	{
		if (cur->item == item)
			return -1; // 중복이면 삽입 안 함

		if (cur->item > item)
		{
			insertNode(ll, index, item); // 현재 위치에 삽입
			return index;
		}

		cur = cur->next;
		index++;
	}

	// 끝까지 왔으면 맨 뒤에 삽입
	insertNode(ll, index, item);
	return index;
}

///////////////////////////////////////////////////////////////////////////////////

// 리스트 출력
// 현재 연결 리스트에 들어 있는 값을 처음부터 끝까지 출력
// cur : 현재 보고 있는 노드

void printList(LinkedList *ll)
{

	ListNode *cur;
	if (ll == NULL)
		return;
	cur = ll->head;

	if (cur == NULL)
		printf("Empty");
	while (cur != NULL)
	{
		printf("%d ", cur->item);
		cur = cur->next;
	}
	printf("\n");
}

// 리스트 전체 삭제
// cur : 현재 삭제할 노드
// tmp : 다음 노드 잠깐 저장용
void removeAllItems(LinkedList *ll)
{
	ListNode *cur = ll->head;
	ListNode *tmp;

	while (cur != NULL)
	{
		tmp = cur->next;
		free(cur);
		cur = tmp;
	}
	ll->head = NULL;
	ll->size = 0;
}

// 특정 위치 노드 찾기
// 리스트에서 특정 index 위치의 노드 주소를 찾아서 반환하는 함수

ListNode *findNode(LinkedList *ll, int index)
{

	ListNode *temp;

	if (ll == NULL || index < 0 || index >= ll->size)
		return NULL;

	temp = ll->head;

	if (temp == NULL || index < 0)
		return NULL;

	while (index > 0)
	{
		temp = temp->next;
		if (temp == NULL)
			return NULL;
		index--;
	}

	return temp;
}

// 특정 위치에 실제 삽입
// 리스트의 특정 위치(index)에 새 노드를 실제로 삽입하는 함수
// ll : 대상 리스트
// index : 삽입할 위치
// value : 삽입할 값

int insertNode(LinkedList *ll, int index, int value)
{

	ListNode *pre, *cur;

	if (ll == NULL || index < 0 || index > ll->size + 1)
		return -1;

	// If empty list or inserting first node, need to update head pointer
	// 빈 리스트일 때 : 새 노드가 첫 노드가 됨
	// index == 0일 때 : 맨 앞에 삽입해야 하므로 head가 바뀜

	if (ll->head == NULL || index == 0)
	{
		cur = ll->head;
		ll->head = malloc(sizeof(ListNode));
		ll->head->item = value;
		ll->head->next = cur;
		ll->size++;
		return 0;
	}

	// Find the nodes before and at the target position
	// Create a new node and reconnect the links
	// 중간/뒤 삽입
	// index - 1 위치 노드를 찾음 → pre
	// 원래 그 다음 노드를 cur에 저장
	// 새 노드를 만들어 pre->next에 연결
	// 새 노드의 next는 원래 있던 cur

	if ((pre = findNode(ll, index - 1)) != NULL)
	{
		cur = pre->next;
		pre->next = malloc(sizeof(ListNode));
		pre->next->item = value;
		pre->next->next = cur;
		ll->size++;
		return 0;
	}

	return -1;
}

// 리스트의 특정 위치에 있는 노드를 삭제하는 함수

int removeNode(LinkedList *ll, int index)
{

	ListNode *pre, *cur;

	// Highest index we can remove is size-1
	if (ll == NULL || index < 0 || index >= ll->size)
		return -1;

	// If removing first node, need to update head pointer
	if (index == 0)
	{
		cur = ll->head->next;
		free(ll->head);
		ll->head = cur;
		ll->size--;

		return 0;
	}

	// Find the nodes before and after the target position
	// Free the target node and reconnect the links
	if ((pre = findNode(ll, index - 1)) != NULL)
	{

		if (pre->next == NULL)
			return -1;

		cur = pre->next;
		pre->next = cur->next;
		free(cur);
		ll->size--;
		return 0;
	}

	return -1;
}
