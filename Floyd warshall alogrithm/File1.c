/*
* 1.Floyd warshall algorithm implementation using matrix
* 2.Prim's Algorithems find minimum spanning tree
*/

#include <stdio.h>
#define INF 99999
#define PARMANENT 1
#define TEMPORARY 0

int static_graph[4][4] = { {0, 2, 0, 9},
							{3, 0, 4, 7},
							{0, 6, 0, 2},
							{14, 0, 4, 0}
						  };

int distance[4][4], parent[4][4];

int floyd_warshall(int(*graph)[4]) {
	int i, j, k;
	for(i = 0; i < 4; ++i) {
		for(j = 0; j < 4; ++j)  {
		   if(!static_graph[i][j]) {
			   distance[i][j] = INF;
			   parent[i][j] = -1;
		   }
		   else {
			   distance[i][j] = static_graph[i][j];
			   parent[i][j] = i;
		   }
		}
	}

	for(k = 0; k < 4; ++k) {
		for(i = 0; i < 4; ++i) {
			for(j = 0; j < 4; ++j) {
				if(distance[i][j] > distance[i][k] + distance[k][j]) {
					distance[i][j] = distance[i][k] + distance[k][j];
					parent[i][j] = parent[k][j];
				}
			}
		}
	}

	for(i = 0; i < 4; ++i) {
		if(distance[i][i] < 0) {
			printf("Negative weight exist.\n");
			return 1;
		}
	}
	return 0;
}

int find_shortest_path(int src, int dst) {
	if(parent[src][dst] != INF) {
		if(parent[src][dst] != src) {
			dst = find_shortest_path(parent[src][dst], dst);
		}
		printf("%d -> %d weight %d\n", dst, src, distance[src][dst]);
	}
	return src;
}

int main() {
	if(floyd_warshall(static_graph) == 0)
		find_shortest_path(0, 3);
	getch();
	return 0;
}
