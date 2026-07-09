#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include "adjacency_matrix.h"
int main() {
	Graph g;
	FirstGraph(&g);
	int choice;
	char from, to, vertex;
	int weight;
    while (1) {
        ShowMenu();
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("请输入要添加的景点（单字符）：");
            scanf(" %c", &vertex);
            AddVertex(&g, vertex);
            break;

        case 2:
            printf("请输入起点、终点和权值（如 A B 5）：");
            scanf(" %c %c %d", &from, &to, &weight);
            AddEdge(&g, from, to, weight);
            break;

        case 3:
            printGraph(g);
            break;

        case 4:
            DisplayVertices(g);
            break;

        case 0:
            printf("感谢使用，再见！\n");
            return 0;

        default:
            printf("无效选择，请重新输入。\n");
        }
    }
	return 0;
}
