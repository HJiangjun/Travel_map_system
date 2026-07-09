#define _CRT_SECURE_NO_WARNINGS
#include "adjacency_matrix.h"
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
int getIndex(Graph* g, char ch) {
	for (int i = 0; i < g->vertexCount; i++) {
		if (ch == g->data[i]) {
			return i;
		}
	}
	return -1;
}
void FirstGraph(Graph* g) {
	printf("请输入图的顶点数和边数:\n");
	int a, b;
	scanf("%d %d", &a, &b);
	if (a > MAX) {
		printf("输入的顶点数大于MAX\n");
		return;
	}
	g->vertexCount = a;
	g->edgeCount = b;
	for (int i = 0; i < MAX; i++) {
		for (int j = 0; j < MAX; j++) {
			g->edge[i][j] = 0;
		}
	}
	for (int i = 0; i < g->vertexCount; i++) {
		printf("请输入第%d个顶点：",i+1);
		scanf(" %c", &(g->data[i]));
		printf("\n");
	}
	int i = 0;
	while(i < g->edgeCount) {
		printf("请输入第%d条边的起始点，终点和权值：",i+1);
		char r, l;
		int p;
		scanf(" %c %c %d", &r, &l,&p);
		int q = getIndex(g, r);
		int w = getIndex(g, l);
		if (q == -1 || w == -1) {
			printf("输入的起始点和终点有问题，请重新输入\n");
			continue;
		}
		g->edge[q][w] = p;
		g->edge[w][q] = p;
		i++;
	}
}
void printGraph(Graph g) {
	printf("\n====邻接矩阵====\n");
	printf("    ");
	for (int i = 0; i < g.vertexCount; i++) {
		printf("%c  ", g.data[i]);
	}
	printf("\n");
	for (int i = 0; i < g.vertexCount; i++) {
		printf("%c  ", g.data[i]);
		for (int j = 0; j < g.vertexCount; j++) {
			printf("%d  ", g.edge[i][j]);
		}
		printf("\n");
	}
	printf("============\n");
}
int AddVertex(Graph* g, char vertex) {
	if (g->vertexCount >= MAX) {
		printf("景点数量已经达上限(%d)!\n", MAX);
		return -1;
	}
	if (getIndex(g, vertex) != -1) {
		printf("景点'%c'已存在！\n", vertex);
		return -1;
	}
	g->data[g->vertexCount] = vertex;
	for (int i = 0; i <= g->vertexCount; i++) {
		g->edge[i][g->vertexCount] = 0;
		g->edge[g->vertexCount][i] = 0;
	}
	g->vertexCount++;
	printf("景点'%c'添加成功！当前景点数：%d\n", vertex, g->vertexCount);
	return 0;
}
int AddEdge(Graph* g, char from, char to, int weight) {
	int i = getIndex(g, from);
	int j = getIndex(g, to);
	if (i == -1 || j == -1) {
		printf("输入景点不存在，请先添加景点！\n");
		return -1;
	}
	if (i == j) {
		printf("不能添加起点和终点相同的边！\n");
		return -1;
	}
	if (g->edge[i][j] != 0) {
		printf("路径%c->%c存在，权值由%d改为%d\n", from, to, g->edge[i][j], weight);
	}
	else {
		g->edgeCount++;
	}
	g->edge[i][j] = weight;
	g->edge[j][i] = weight;
	printf("路径%c->%c添加成功！权值：%d\n", from, to, weight);
	return 0;
}
void DisplayVertices(Graph g) {
	printf("\n====景点列表====\n");
	if (g.vertexCount == 0) {
		printf("当前没有景点！\n");
		return;
	}
	printf("编号\t景点\n");
	for (int i = 0; i < g.vertexCount; i++) {
		printf("%d\t%c\n", i + 1, g.data[i]);
	}
	printf("总景点数：%d\n", g.vertexCount);
	printf("==========\n");
}
void ShowMenu() {
	printf("\n--- 景区路径规划系统 ---\n");
	printf("1. 添加景点\n");
	printf("2. 添加路径\n");
	printf("3. 显示景区图（邻接矩阵）\n");
	printf("4. 显示景点列表\n");
	printf("0. 退出\n");
	printf("请选择操作：");
}
