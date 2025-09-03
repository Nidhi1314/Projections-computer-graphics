#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <iostream>
using namespace std;

struct Point3D { 
    float x, y, z; 
    Point3D(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
};

struct Point2D { 
    float x, y; 
    Point2D(float x = 0, float y = 0) : x(x), y(y) {}
};

// 3D Cube vertices (8 vertices of a unit cube)
vector<Point3D> cubeVertices = {
    Point3D(-1, -1, -1), Point3D(1, -1, -1), Point3D(1, 1, -1), Point3D(-1, 1, -1), // back face
    Point3D(-1, -1,  1), Point3D(1, -1,  1), Point3D(1, 1,  1), Point3D(-1, 1,  1)  // front face
};

// Cube edges (12 edges connecting vertices)
vector<pair<int, int>> cubeEdges = {
    {0,1}, {1,2}, {2,3}, {3,0}, // back face edges
    {4,5}, {5,6}, {6,7}, {7,4}, // front face edges
    {0,4}, {1,5}, {2,6}, {3,7}  // connecting edges
};

// Pyramid vertices (5 vertices: 4 base + 1 apex)
vector<Point3D> pyramidVertices = {
    Point3D(-1, -1, 0), Point3D(1, -1, 0), Point3D(1, 1, 0), Point3D(-1, 1, 0), // base
    Point3D(0, 0, 2)  // apex
};

// Pyramid edges
vector<pair<int, int>> pyramidEdges = {
    {0,1}, {1,2}, {2,3}, {3,0}, // base edges
    {0,4}, {1,4}, {2,4}, {3,4}  // edges to apex
};

float rotationAngle = 0.0f;
bool showCube = true;  // toggle between cube and pyramid
bool rotating = true;

// Mathematical Formulas for Projections

// ORTHOGONAL PROJECTION
// Formula: Porth = (x, y) - simply discard z coordinate
// This preserves parallel lines and maintains true proportions
Point2D orthogonalProjection(Point3D point) {
    return Point2D(point.x, point.y);
}

// PERSPECTIVE PROJECTION  
// Formula: Ppersp = (d*x/(d+z), d*y/(d+z)) where d = viewing distance
// This creates foreshortening effect - objects appear smaller when farther
Point2D perspectiveProjection(Point3D point, float viewingDistance = 4.0f) {
    float denominator = viewingDistance + point.z;
    if (abs(denominator) < 0.001f) denominator = 0.001f; // avoid division by zero
    return Point2D((viewingDistance * point.x) / denominator, 
                   (viewingDistance * point.y) / denominator);
}

// Apply 3D rotation around Y-axis
Point3D rotateY(Point3D point, float angle) {
    float cosA = cos(angle);
    float sinA = sin(angle);
    return Point3D(point.x * cosA - point.z * sinA,
                   point.y,
                   point.x * sinA + point.z * cosA);
}

void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Get current object data
    vector<Point3D>& vertices = showCube ? cubeVertices : pyramidVertices;
    vector<pair<int, int>>& edges = showCube ? cubeEdges : pyramidEdges;
    
    // Main title
    glColor3f(1, 1, 1);
    drawText(-0.45f, 0.95f, "3D Projection Demonstration - Press C/P for objects, R to toggle rotation");
    
    // Object info
    glColor3f(1, 1, 0);
    string objectName = showCube ? "Current Object: CUBE" : "Current Object: PYRAMID";
    drawText(-0.95f, 0.85f, objectName.c_str());
    
    // LEFT SIDE: ORTHOGONAL PROJECTION
    glViewport(0, 0, 400, 600);
    glLoadIdentity();
    
    glColor3f(1, 1, 1);
    drawText(-0.9f, 0.8f, "ORTHOGONAL PROJECTION");
    drawText(-0.9f, 0.7f, "Formula: P(x,y) = (x, y)");
    drawText(-0.9f, 0.6f, "Properties:");
    drawText(-0.9f, 0.5f, "- Parallel lines remain parallel");
    drawText(-0.9f, 0.4f, "- No foreshortening");
    drawText(-0.9f, 0.3f, "- True proportions preserved");
    
    glColor3f(1, 0, 0); // Red for orthogonal
    glBegin(GL_LINES);
    for (auto& edge : edges) {
        for (int i = 0; i < 2; i++) {
            Point3D vertex = vertices[i == 0 ? edge.first : edge.second];
            if (rotating) vertex = rotateY(vertex, rotationAngle);
            Point2D projected = orthogonalProjection(vertex);
            glVertex2f(projected.x * 0.3f, projected.y * 0.3f);
        }
    }
    glEnd();
    
    // RIGHT SIDE: PERSPECTIVE PROJECTION
    glViewport(400, 0, 400, 600);
    glLoadIdentity();
    
    glColor3f(1, 1, 1);
    drawText(-0.9f, 0.8f, "PERSPECTIVE PROJECTION");
    drawText(-0.9f, 0.7f, "Formula: P(x,y) = (d*x/(d+z), d*y/(d+z))");
    drawText(-0.9f, 0.6f, "Properties:");
    drawText(-0.9f, 0.5f, "- Parallel lines converge");
    drawText(-0.9f, 0.4f, "- Foreshortening effect");
    drawText(-0.9f, 0.3f, "- Realistic depth perception");
    
    glColor3f(0, 1, 0); // Green for perspective
    glBegin(GL_LINES);
    for (auto& edge : edges) {
        for (int i = 0; i < 2; i++) {
            Point3D vertex = vertices[i == 0 ? edge.first : edge.second];
            if (rotating) vertex = rotateY(vertex, rotationAngle);
            Point2D projected = perspectiveProjection(vertex, 5.0f);
            glVertex2f(projected.x * 0.3f, projected.y * 0.3f);
        }
    }
    glEnd();
    
    // Reset viewport
    glViewport(0, 0, 800, 600);
    
    glutSwapBuffers();
}

void timer(int value) {
    if (rotating) {
        rotationAngle += 0.02f;
        if (rotationAngle > 2 * M_PI) rotationAngle -= 2 * M_PI;
    }
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'c':
        case 'C':
            showCube = true;
            cout << "Switched to CUBE" << endl;
            break;
        case 'p':
        case 'P':
            showCube = false;
            cout << "Switched to PYRAMID" << endl;
            break;
        case 'r':
        case 'R':
            rotating = !rotating;
            cout << "Rotation " << (rotating ? "ENABLED" : "DISABLED") << endl;
            break;
        case 27: // ESC key
            exit(0);
            break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    cout << "=== 3D PROJECTION DEMONSTRATION ===" << endl;
    cout << "This program demonstrates the mathematical difference between:" << endl;
    cout << "1. ORTHOGONAL PROJECTION: P(x,y) = (x, y)" << endl;
    cout << "2. PERSPECTIVE PROJECTION: P(x,y) = (d*x/(d+z), d*y/(d+z))" << endl;
    cout << "\nControls:" << endl;
    cout << "C - Show Cube" << endl;
    cout << "P - Show Pyramid" << endl;
    cout << "R - Toggle Rotation" << endl;
    cout << "ESC - Exit" << endl;
    cout << "\nGraphics window opened." << endl;
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("3D Projection: Orthogonal vs Perspective");
    
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);
    
    glutMainLoop();
    return 0;
}
