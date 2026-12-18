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

int static_graph2[5][5] = { {0, 6, 2, 0, 0},
							{6, 0, 14, 0, 11},
							{2, 14, 0, 7, 8},
							{0, 0, 7, 0, 0},
							{0, 11, 8, 0, 0}
						  };
int distance2[5][5];
int table[5][3];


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

/***********************************************/
void create_table(void) {
	int i, j;
	int smallest, index;
	for(i = 0; i < 5; ++i) {
		for(j = 0; j < 5; ++j)  {
		   if(!static_graph2[i][j])
			   distance2[i][j] = INF;
		   else
			   distance2[i][j] = static_graph2[i][j];
		}
	}
	//default initialization table
	for(i = 0; i < 5; ++i) {
		//vertex lenght
		table[i][0] = INF;
		//predecessor
		table[i][1] = -1;
		//status
		table[i][2] = TEMPORARY;
	}

//	starting vertex
	table[0][0] = 0;
	table[0][2] = PARMANENT;

	for(i = 0; i < 5; ++i) {
		smallest = INF;
		for(j = 0; j < 5; ++j) {
			if(table[j][2] != PARMANENT) {
                if(distance2[i][j] < table[j][0]) {
					table[j][0] = distance2[i][j];
					table[j][1] = i;
                }
				if(smallest > table[j][0]) {
					smallest = table[j][0];
					index = j;
				}
			}
		}
		if(table[index][2] != PARMANENT)
			table[index][2] = PARMANENT;
	}
}

void print_minimum_spanning_tree(void) {
	int total_weight = 0, i;
	printf("source\tdestination\tweight\n");
	for(i = 1; i < 5; ++i) {
		printf("%d \t %d \t %d\n", table[i][1], i, table[i][0]);
		total_weight+=table[i][0];
	}
	printf("minimum spanning tree total weight %d", total_weight);
}

int main() {
//	if(floyd_warshall(static_graph) == 0)
//		find_shortest_path(0, 3);

	create_table();
	print_minimum_spanning_tree();
	getch();
	return 0;
}
