# 3D Projections in Computer Graphics

C++ OpenGL demonstration comparing **Orthogonal** and **Perspective** projections.

## Projection Formulas

**Projection** transforms 3D objects into 2D for screen display.

### Orthogonal Projection
```
P(x,y) = (x, y)
```
- Preserves parallel lines and proportions
- Used in technical drawings

### Perspective Projection  
```
P(x,y) = (d×x/(d+z), d×y/(d+z))
```
- Creates realistic depth (distant objects appear smaller)
- Used in games and realistic rendering

## Prerequisites

- MSYS2/MinGW with GCC
- OpenGL libraries: `freeglut`, `opengl32`, `glu32`

## How to Run

1. **Compile:**
   ```bash
   g++ main.cpp -lfreeglut -lopengl32 -lglu32 -o projection.exe
   ```

2. **Run:**
   ```bash
   ./projection.exe
   ```

## Controls

| Key | Action |
|-----|--------|
| `C` | Switch to Cube |
| `P` | Switch to Pyramid |
| `R` | Toggle Rotation |
| `ESC` | Exit |
