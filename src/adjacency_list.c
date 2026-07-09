#include"adjacency_list.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

AdjacencyList* al_create(bool derected)
{
	AdjacencyList *graph = (AdjacencyList*)malloc(sizeof(AdjacencyList));
	if(graph == NULL) {
		return NULL;
	}
	for(int i = 0; i < MAX_VERTEX_NUM; i++) {
		graph->vex[i].data = '\0';
		graph->vex[i].firstEdge = NULL;
	}
	graph->vexnum = 0;
	graph->arcnum = 0;
	graph->derected = derected;
	return graph;
}

int al_addVertex(AdjacencyList* graph, char data)
{
	if(graph == NULL) {
		return -1;
	}
	graph->vex[graph->vexnum].data = data;
	graph->vex[graph->vexnum].firstEdge = NULL;
	return graph->vexnum++;
}

int  al_addEdge(AdjacencyList* graph, int from, int to, int weight)
{
	if(graph == NULL) {
		return -1;
	}
	if(from < 0 || from >= graph->vexnum || to < 0 || to >= graph->vexnum) {
		return  -1;
	}
	EdgeNode *p = (EdgeNode *)malloc(sizeof(EdgeNode));
	p->adjVertex = to;
	p->weight = weight;
	p->next = graph->vex[from].firstEdge;
	graph->vex[from].firstEdge = p;
	graph->arcnum++;
	return 0;
} 

int al_findVertex(AdjacencyList *graph, char data)
{
	if(graph == NULL) {
		return -1;
	}
	for(int i = 0; i < graph->vexnum; i++) {
		if(graph->vex[i].data == data) {
			return i;
		}
	}		 
	return -1;
}

int al_getEdge(AdjacencyList *graph, int from, int to)
{
	if(graph == NULL) {
		return -1;
	}
	EdgeNode *p = graph->vex[from].firstEdge;
	while(p != NULL) {
		if(p->adjVertex == to) {
			return p->weight;
		}
		p = p->next;
	}
	return -1;
}

int al_updateVertex(AdjacencyList* graph, int index, char newData)
{
	if(graph == NULL) {
		return -1;
	}
	if(index > graph->vexnum || index < 0) {
		return -1;
	}
	graph->vex[index].data = newData;
	return 0;
 } 
 
int al_updateEdge(AdjacencyList* graph, int from, int to, int newWeight)
{
	if(graph == NULL) {
		return -1;
	}
	if(from < 0 || from >= graph->vexnum || to < 0 || to >= graph->vexnum) {
		return -1;
	}
	EdgeNode *p = graph->vex[from].firstEdge;
	while(p!=NULL) {
		if(p->adjVertex == to) {
			p->weight = newWeight;
			if(!graph->derected && from != to) {
				EdgeNode* reverse = graph->vex[to].firstEdge;
				while(reverse != NULL) {
					if(reverse->adjVertex == from) {
						reverse->weight = newWeight;
						break;
					}
					reverse = reverse->next;
				} 
			}
			return 0;
		}
		p = p->next;
	}
	return -1;
} 

bool visited[MAX_VERTEX_NUM];

static void dfs(AdjacencyList *graph, int v)
{
	visited[v] = true;
	printf("%c ", graph->vex[v].data);
	EdgeNode *current = graph->vex[v].firstEdge;
	while(current != NULL) {
		if(!visited[current->adjVertex]) {
			dfs(graph, current->adjVertex);
		}
		current = current->next;
	}
}

void al_dfs(AdjacencyList *graph, int start)
{
	if(graph == NULL) return;
	if(start < 0 || start >= graph->vexnum) return;
	for(int i = 0; i < graph->vexnum; i++)
		visited[i] = false;
	dfs(graph, start);
}

int al_removeEdge(AdjacencyList* graph, int from, int to)
{
	if(graph == NULL) return -1;
	if(from < 0 || from >= graph->vexnum || to < 0 || to >= graph->vexnum) return -1;
	bool found = false;
	EdgeNode *p = graph->vex[from].firstEdge;
	EdgeNode *q = NULL;
	while(p != NULL) {
		if(p->adjVertex == to) {
			if(q == NULL) {
				graph->vex[from].firstEdge = p->next;
			} else {
				q->next = p->next;
			}
			free(p);
			found = true;
			break;
 		}
 		q = p;
 		p = p->next;
	}
	if(!found) return -1;

	if(!graph->derected && to != from) {
		EdgeNode *r = graph->vex[to].firstEdge;
		EdgeNode *t = NULL;
		while(r != NULL) {
			if(r->adjVertex == from) {
				if(t == NULL) {
					graph->vex[to].firstEdge = r->next;
				} else {
					t->next = r->next;
				}
				free(r);
				break;
			}
			t = r;
			r = r->next;
		}
	}
	graph->arcnum--;
	return 0;
}

int al_removeVertex(AdjacencyList* graph, int index)
{
	if(graph == NULL) return -1;
	if(index < 0 || index >= graph->vexnum) return -1;
	int i;
	EdgeNode* p;
	EdgeNode *q, *prev;
	p = graph->vex[index].firstEdge;
	while(p != NULL) {
		q = p->next;
		graph->arcnum--;
		free(p);
		p = q;
 	}
	for(i = 0; i < graph->vexnum; i++) {
		if(i == index) continue;
		
		prev = NULL;
		p = graph->vex[i].firstEdge;
		while(p != NULL) {
			if(p->adjVertex == index) {
				if(prev == NULL) {
					graph->vex[i].firstEdge = p->next;
				} else {
					prev->next = p->next;
				}
				q = p->next;
				graph->arcnum--;
				free(p);
				p = q;
				continue;
			}
			if(p->adjVertex > index) {
				p->adjVertex--;
			}
			prev = p;
			p = p->next;
		} 
	}
	for(i = index; i < graph->vexnum - 1; i++) {
		graph->vex[i].data = graph->vex[i+1].data;
		graph->vex[i].firstEdge = graph->vex[i+1].firstEdge;
	}
	
	graph->vexnum--;
	graph->vex[graph->vexnum].data = '\0';
	graph->vex[graph->vexnum].firstEdge = NULL;
	return 0;
}

void al_print(AdjacencyList* graph)
{
	if(graph == NULL) {
		return;
	}
	for(int i = 0; i < graph->vexnum; i++) {
		printf("%c", graph->vex[i].data);
		EdgeNode *p = graph->vex[i].firstEdge;
		while(p){
			printf("-(%d)->%c", p->weight, graph->vex[p->adjVertex].data);
			p = p->next;
		}
		printf("\n");
	}
}

void al_printEdges(AdjacencyList* graph)
{
	if (graph == NULL) {
		return;
	}
	for (int i = 0; i < graph->vexnum; i++) {
		EdgeNode* p = graph->vex[i].firstEdge;
		while (p != NULL) {
			printf("%c -> %c, weight: %d\n", graph->vex[i].data, graph->vex[p->adjVertex].data, p->weight);
			p = p->next;
		}
	}
}

void al_destroy(AdjacencyList* graph)
{
	if (graph == NULL) {
		return;
	}
	for (int i = 0; i < graph->vexnum; i++) {
		EdgeNode* p = graph->vex[i].firstEdge;
		while (p != NULL) {
			EdgeNode* q = p->next;
			free(p);
			p = q;
		}
	}
	free(graph);
}
