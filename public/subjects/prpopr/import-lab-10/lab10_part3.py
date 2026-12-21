import pygame
import random
import sys

pygame.init()
screen = pygame.display.set_mode((800, 600))
pygame.display.set_caption("Игровой лабиринт")
clock = pygame.time.Clock()
font = pygame.font.SysFont("arial", 24)

def label(text, x=20, y=15):
    screen.blit(font.render(text, True, (30, 30, 30)), (x, y))

def events():
    for event in pygame.event.get():
        if event.type == pygame.QUIT or event.type == pygame.KEYDOWN and event.key == pygame.K_ESCAPE:
            pygame.quit()
            sys.exit()
        yield event

def frame():
    pygame.display.flip()
    clock.tick(60)

def maze():
    w,h = 19,15
    grid = [[1]*w for i in range(h)]
    stack = [(1,1)]
    grid[1][1] = 0
    while stack:
        x,y = stack[-1]
        choices = []
        for dx,dy in [(2,0),(-2,0),(0,2),(0,-2)]:
            nx,ny = x+dx,y+dy
            if 0 < nx < w-1 and 0 < ny < h-1 and grid[ny][nx]:
                choices.append((nx,ny))
        if choices:
            nx,ny = random.choice(choices)
            grid[(y+ny)//2][(x+nx)//2] = 0
            grid[ny][nx] = 0
            stack.append((nx,ny))
        else:
            stack.pop()
    x,y = 1,1
    goal = (w-2,h-2)
    while True:
        for event in events():
            if event.type == pygame.KEYDOWN:
                if event.key == pygame.K_r:
                    return
                dx,dy = 0,0
                if event.key == pygame.K_LEFT:
                    dx = -1
                if event.key == pygame.K_RIGHT:
                    dx = 1
                if event.key == pygame.K_UP:
                    dy = -1
                if event.key == pygame.K_DOWN:
                    dy = 1
                if not grid[y+dy][x+dx] and (x,y) != goal:
                    x += dx
                    y += dy
        screen.fill((245,245,245))
        label("Лабиринт — стрелки, R — новый лабиринт")
        for i in range(h):
            for j in range(w):
                color = (55,65,80) if grid[i][j] else (255,255,255)
                pygame.draw.rect(screen,color,(95+j*32,65+i*32,32,32))
        pygame.draw.rect(screen,(50,180,80),(95+goal[0]*32,65+goal[1]*32,32,32))
        pygame.draw.circle(screen,(40,120,230),(111+x*32,81+y*32),12)
        if (x,y) == goal:
            label("Выход найден!",20,560)
        frame()


while True:
    maze()
