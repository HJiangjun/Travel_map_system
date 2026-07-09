#define _CRT_SECURE_NO_WARNINGS
#include"adjacency_list.h"
#include<stdio.h>
#include<stdlib.h>

static int readInt()
{
	int val;
	while (scanf("%d", &val) != 1) {
		while (getchar() != '\n');
		printf("请输入数字: ");
	}
	return val;
}

int main()
{
	system("chcp 65001");
	printf("欢迎使用旅游地图系统\n");
	printf("=====================================\n\n");
	AdjacencyList* graph = al_create(true);
	if (graph == NULL) {
		return 1;
	}
	int choice;
	while (1) {
		printf("\n1. 添加旅游景点\n");
		printf("2. 添加旅游路径\n");
		printf("3. 显示景区图\n");
		printf("4. 显示景点链表\n");
		printf("5. 退出\n");
		printf("请输入命令: ");
		choice = readInt();

		if (choice == 1) {
			printf("请输入旅游景点名称(单个字符): ");
			getchar();
			char name = getchar();
			al_addVertex(graph, name);
		}
		else if (choice == 2) {
			printf("景点列表: ");
			for (int i = 0; i < graph->vexnum; i++) {
				printf("%d:%c  ", i, graph->vex[i].data);
			}
			printf("\n请输入起点编号: ");
			int from = readInt();
			printf("请输入终点编号: ");
			int to = readInt();
			printf("请输入权重: ");
			int weight = readInt();
			if (al_addEdge(graph, from, to, weight) != 0) {
				printf("添加失败，请检查编号是否有效\n");
			}
		}
		else if (choice == 3) {
			al_print(graph);
		}
		else if (choice == 4) {
			al_printEdges(graph);
		}
		else if (choice == 5) {
			break;
		}
		else {
			printf("无效的选择，请重新输入\n");
		}
	}
	al_destroy(graph);
	return 0;
}
