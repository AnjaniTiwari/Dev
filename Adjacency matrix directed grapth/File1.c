#include <stdio.h>
#define SIZE 20
#define INFINITE 99999

int graph[SIZE][SIZE];
int total_vertices;
int highest_vertex;
void create_graph(void) {
	while(1) {
		int source, destination;
		printf("Enter vertices for exit (-1, -1): ");
		scanf("%d%d", &source, &destination);
		if(source == -1 && destination == -1)
			break;
		else if((source >= 0 && source < SIZE) &&
				(destination >=0 && destination < SIZE)) {
			printf("Enter weight of vertex (%d, %d): ", source, destination);
			scanf("%d", &graph[source][destination]);
			++total_vertices;
			if(source > destination) {
				if(source > highest_vertex)
					highest_vertex = source;
			}
			else {
            	if(destination > highest_vertex)
					highest_vertex = destination;
            }
		}
		else {
			printf("vertices %d and %d is out of range enter 0 to %d\n", source,
				destination, SIZE-1);
		}
	}
}

void find_path(int index, unsigned int* dist, int* parent) {
	if(parent[index] != -1) {
		find_path(parent[index], dist, parent);
		printf("-> %d ", index);
	}
	else
		printf("%d ", index);
}
void trace_path(int src, int dest, unsigned int* dist, int* parent) {
	find_path(dest, dist, parent);
	printf("total distance %d", dist[dest]);
}

void bellman_ford(void) {
	int source, destination;
	int distance[SIZE];
	int parent[SIZE];
	int i, j, x;

	for(i = 0; i <= total_vertices; ++i) {
		distance[i] = INFINITE;
		parent[i] = -1;
	}

	printf("Enter source vertex to destination vertex sortest path.");
	scanf("%d%d", &source, &destination);
	if((source >= 0 && source < SIZE) &&
	   (destination >=0 && destination < SIZE)) {
	   distance[source] = 0;
	   for(x = 0; x <= total_vertices; ++x) {
		   for(i = 0; i <= highest_vertex; ++i) {
			   for(j = 0; j <= highest_vertex; ++j) {
				   if(graph[i][j] != 0) {
					   if(distance[i] + graph[i][j] < distance[j]) {
						   if(x == total_vertices) {
							   printf("In this graph negative cycle exists bellman ford cannot find shortest path.\n");
							   return;
						   }
						   distance[j] = distance[i] + graph[i][j];
						   parent[j] = i;
					   }
				   }
			   }
		   }
	   }
	   trace_path(source, destination, distance, parent);
	}
	else {
		printf("vertices %d and %d is out of range enter 0 to %d\n", source,
				destination, SIZE-1);
	}
}

int main() {
	create_graph();
	bellman_ford();
    getch();
	return 0;
}
