#ifndef ADJACENCY_LIST_H
#define ADJACENCY_LIST_H

#include<stdbool.h>

#define MAX_VERTEX_NUM 20

typedef struct EdgeNode{
	int adjVertex;
	int weight;
	struct EdgeNode *next;
}EdgeNode;

typedef struct {
	char data;
	EdgeNode *firstEdge;
}VertexNode;

typedef struct {
	VertexNode vex[MAX_VERTEX_NUM];
	int vexnum;
	int arcnum; 
	bool derected;
}AdjacencyList;

AdjacencyList* al_create(bool derected);
int al_addVertex(AdjacencyList* graph, char data);
int al_addEdge(AdjacencyList* graph, int from, int to, int weight);
int al_findVertex(AdjacencyList* graph, char data);
int al_getEdge(AdjacencyList* graph, int from, int to);
int al_updateVertex(AdjacencyList* graph, int index, char newData);
int al_updateEdge(AdjacencyList* graph, int from, int to, int newWeight);
void al_print(AdjacencyList* graph);
void al_printEdges(AdjacencyList* graph);
void al_dfs(AdjacencyList* graph, int start);
int al_removeEdge(AdjacencyList* graph, int from, int to);
int al_removeVertex(AdjacencyList* graph, int index);
void al_destroy(AdjacencyList* graph);

#endif
