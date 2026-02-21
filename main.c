#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define EMPTY_CHAR "  "
#define SCREEN_SIZE 30
#define POINT_CHAR "█ "
#define AXIS_CHAR "* "

typedef struct {
  float x, y;
} Point2D;

typedef struct {
  float x, y, z;
} Point3D;

int screen_data[SCREEN_SIZE][SCREEN_SIZE] = {0};

void drawScreen() {
  char buffer[SCREEN_SIZE * SCREEN_SIZE * 5 + SCREEN_SIZE + 1];
  buffer[0] = '\0';

  for (int i = 0; i < SCREEN_SIZE; i++) {
    for (int j = 0; j < SCREEN_SIZE; j++) {
			int color = screen_data[i][j];
      strcat(buffer, color == 1 ? POINT_CHAR : color == 2 ? AXIS_CHAR : EMPTY_CHAR);
		}
    strcat(buffer, "\n");
  }

  printf("\033[H");
  printf("%s", buffer);
  fflush(stdout);
}

void clearScreen() {
  for (int i = 0; i < SCREEN_SIZE; i++)
    for (int j = 0; j < SCREEN_SIZE; j++) screen_data[i][j] = 0;
}

void drawPoint(Point2D point, int color) {
  int x = (int)(point.x + SCREEN_SIZE / 2);
  int y = (int)(point.y + SCREEN_SIZE / 2);
  if (x >= 0 && x < SCREEN_SIZE && y >= 0 && y < SCREEN_SIZE)
    screen_data[y][x] = color;
}

void drawLine(Point2D start, Point2D end, int color) {
  int x1 = (int)(start.x + SCREEN_SIZE / 2);
  int y1 = (int)(start.y + SCREEN_SIZE / 2);
  int x2 = (int)(end.x + SCREEN_SIZE / 2);
  int y2 = (int)(end.y + SCREEN_SIZE / 2);

  int dx = abs(x2 - x1);
  int dy = abs(y2 - y1);
  int sx = (x1 < x2) ? 1 : -1;
  int sy = (y1 < y2) ? 1 : -1;
  int err = dx - dy;

  while (1) {
    if (x1 >= 0 && x1 < SCREEN_SIZE && y1 >= 0 && y1 < SCREEN_SIZE)
      screen_data[y1][x1] = color;
    if (x1 == x2 && y1 == y2) break;
    int e2 = 2 * err;
    if (e2 > -dy) {
      err -= dy;
      x1 += sx;
    }
    if (e2 < dx) {
      err += dx;
      y1 += sy;
    }
  }
}

void fps(clock_t start, int target) {
  clock_t end = clock();
  double diff = (double)(end - start) / CLOCKS_PER_SEC;
  double target_time = 1.0 / target;

  if (diff < target_time)
    usleep((unsigned int)((target_time - diff) * 1000000));
}

void drawQuad(Point2D quad[], int color) {
  for (int i = 0; i < 4; i++) drawLine(quad[i], quad[(i + 1) % 4], color);
}

void drawAxis() {
  drawLine((Point2D){-SCREEN_SIZE / 2, 0}, (Point2D){SCREEN_SIZE / 2, 0}, 2);
  drawLine((Point2D){0, -SCREEN_SIZE / 2}, (Point2D){0, SCREEN_SIZE / 2}, 2);
}

Point2D project(Point3D point) {
	return (Point2D){point.x, point.y};
}

void drawCube(Point3D cube[], int color) {
	for (int i = 0; i < 8; i++) {
		Point2D projected_cube[8];
		for (int j = 0; j < 8; j++) {
			projected_cube[j] = project(cube[j]);
		}
		drawQuad(projected_cube, color);
	}
}

int main() {
  int running = 1;
  float angle = 0;
	Point3D cube[8] = {
		{ -5, -5, -5 },
		{ 5, -5, -5 },
		{ 5, 5, -5 },
		{ -5, 5, -5 },
		{ -5, -5, 5 },
		{ 5, -5, 5 },
		{ 5, 5, 5 },
		{ -5, 5, 5 }
	};

	while (running) {
    clock_t start = clock();

    clearScreen();
    drawAxis();

		drawCube(cube, 1);
			
    drawScreen();

    fps(start, 30);
  }

  return 0;
}