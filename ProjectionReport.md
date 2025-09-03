# 3D PROJECTION IN COMPUTER GRAPHICS
## Laboratory Report

---

## 1. AIM

To implement and demonstrate the concept of 3D projection in computer graphics, specifically highlighting the mathematical differences and visual importance of Orthogonal and Perspective projections using OpenGL and C++.

**Objectives:**
- Understand the fundamental concepts of 3D to 2D projection
- Implement mathematical formulas for orthogonal and perspective projections
- Create a visual comparison system to demonstrate the differences
- Analyze the practical applications of each projection type

---

## 2. CONCEPT OF PROJECTION

### 2.1 Introduction
Projection is a fundamental concept in computer graphics that involves transforming three-dimensional objects into two-dimensional representations for display on screens. Since computer monitors are inherently 2D surfaces, we need mathematical techniques to represent 3D spatial information in a meaningful way.

### 2.2 Why Projection is Necessary
- **Display Limitation**: Computer screens are 2D surfaces that cannot directly display 3D depth
- **Human Vision Simulation**: Projections help simulate how human eyes perceive 3D objects
- **Technical Drawing**: Essential for engineering, architectural, and technical documentation
- **Real-time Graphics**: Critical for games, simulations, and interactive applications

### 2.3 Types of Projection
There are two primary categories of projection:
1. **Parallel Projection** (includes Orthogonal)
2. **Perspective Projection**

---

## 3. ORTHOGONAL PROJECTION

### 3.1 Definition
Orthogonal projection (also called orthographic projection) is a type of parallel projection where the projection rays are perpendicular to the projection plane. This creates a view where parallel lines remain parallel and there is no foreshortening effect.

### 3.2 Mathematical Formula
```
P_orthogonal(x, y) = (x, y)
```
Where:
- Input: 3D point (x, y, z)
- Output: 2D point (x, y)
- The z-coordinate is simply discarded

### 3.3 Properties
- **Parallel Preservation**: Parallel lines in 3D remain parallel in 2D
- **No Foreshortening**: Objects maintain their true size regardless of distance
- **True Proportions**: Measurements can be taken directly from the projection
- **No Depth Perception**: All objects appear flat, losing depth information

### 3.4 Applications
- Engineering and architectural drawings
- Technical documentation
- CAD software for precise measurements
- Medical imaging (X-rays, technical scans)
- Game development for 2D-style graphics

---

## 4. PERSPECTIVE PROJECTION

### 4.1 Definition
Perspective projection simulates how the human eye or camera sees objects, where distant objects appear smaller than near objects. This creates a realistic sense of depth and three-dimensionality.

### 4.2 Mathematical Formula
```
P_perspective(x, y) = (d·x/(d+z), d·y/(d+z))
```
Where:
- Input: 3D point (x, y, z)
- Output: 2D point (x', y')
- d = viewing distance (distance from viewer to projection plane)
- z = depth coordinate of the point

### 4.3 Detailed Mathematical Explanation
The perspective transformation works by:
1. **Division by Depth**: Points farther from the viewer (larger z values) are divided by larger numbers, making them appear smaller
2. **Viewing Distance**: The parameter 'd' controls the field of view - smaller 'd' creates wider viewing angles
3. **Foreshortening Effect**: Objects appear progressively smaller as they move away from the viewer

### 4.4 Properties
- **Realistic Depth**: Creates natural-looking depth perception
- **Convergence**: Parallel lines appear to converge at vanishing points
- **Foreshortening**: Distant objects appear smaller
- **Non-uniform Scaling**: Objects at different depths have different apparent sizes

### 4.5 Applications
- 3D games and virtual reality
- Movie special effects and animation
- Realistic architectural visualization
- Flight simulators and training software
- Photography and artistic rendering

---

## 5. IMPLEMENTATION DETAILS

### 5.1 Programming Environment
- **Language**: C++
- **Graphics Library**: OpenGL with GLUT
- **Compiler**: GCC with MinGW/MSYS2
- **Platform**: Windows

### 5.2 Data Structures Used
```cpp
struct Point3D {
    float x, y, z;
    Point3D(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}
};

struct Point2D {
    float x, y;
    Point2D(float x = 0, float y = 0) : x(x), y(y) {}
};
```

### 5.3 Key Functions Implementation

#### Orthogonal Projection Function:
```cpp
Point2D orthogonalProjection(Point3D point) {
    return Point2D(point.x, point.y);
}
```

#### Perspective Projection Function:
```cpp
Point2D perspectiveProjection(Point3D point, float viewingDistance = 4.0f) {
    float denominator = viewingDistance + point.z;
    if (abs(denominator) < 0.001f) denominator = 0.001f; // avoid division by zero
    return Point2D((viewingDistance * point.x) / denominator, 
                   (viewingDistance * point.y) / denominator);
}
```

---

## 6. PSEUDO CODE

### 6.1 Main Algorithm
```
BEGIN ProjectionDemo
    INITIALIZE OpenGL window with dual viewport
    DEFINE 3D objects (cube and pyramid vertices)
    SET rotation_angle = 0
    SET viewing_distance = 4.0
    
    WHILE window is open DO
        CLEAR screen
        
        FOR each object edge DO
            // Left viewport - Orthogonal Projection
            SET viewport to left half
            GET 3D points from edge
            APPLY rotation transformation
            PROJECT using orthogonal formula: (x, y) = (x, y)
            DRAW line in red color
            
            // Right viewport - Perspective Projection  
            SET viewport to right half
            GET same 3D points from edge
            APPLY same rotation transformation
            PROJECT using perspective formula: (x', y') = (d*x/(d+z), d*y/(d+z))
            DRAW line in green color
        END FOR
        
        UPDATE rotation_angle
        REFRESH display
    END WHILE
END ProjectionDemo
```

### 6.2 Projection Algorithm Details
```
FUNCTION OrthogonalProject(point3D)
    RETURN Point2D(point3D.x, point3D.y)
END FUNCTION

FUNCTION PerspectiveProject(point3D, distance)
    denominator = distance + point3D.z
    IF denominator ≈ 0 THEN
        denominator = 0.001  // Prevent division by zero
    END IF
    
    projected_x = (distance * point3D.x) / denominator
    projected_y = (distance * point3D.y) / denominator
    
    RETURN Point2D(projected_x, projected_y)
END FUNCTION
```

---

## 7. RESULTS AND ANALYSIS

### 7.1 Visual Comparison
The implementation successfully demonstrates the key differences:

**Orthogonal Projection (Left Side - Red):**
- Maintains consistent object sizes regardless of rotation
- Parallel edges remain parallel
- No depth distortion
- Suitable for technical measurements

**Perspective Projection (Right Side - Green):**
- Objects appear to change size based on depth
- Parallel lines converge creating vanishing points
- Realistic depth perception
- Natural viewing experience

### 7.2 Mathematical Validation
The formulas correctly implement the theoretical concepts:
- Orthogonal: Simple coordinate mapping preserves proportions
- Perspective: Division by (distance + depth) creates proper foreshortening

### 7.3 Interactive Features
- Real-time rotation demonstrates projection behavior
- Object switching (cube/pyramid) shows versatility
- Side-by-side comparison enables direct analysis

---

## 8. CONCLUSION

This implementation successfully demonstrates the fundamental differences between orthogonal and perspective projections in computer graphics. The mathematical formulas accurately represent the theoretical concepts, and the visual comparison clearly shows their practical applications.

**Key Learnings:**
1. Orthogonal projection preserves measurements and parallel relationships
2. Perspective projection creates realistic depth perception through mathematical foreshortening
3. Both projection types serve different purposes in computer graphics applications
4. Real-time visualization enhances understanding of 3D transformation concepts

**Future Enhancements:**
- Implementation of additional projection types (oblique, stereographic)
- Advanced camera controls and viewing transformations
- Integration with more complex 3D models and lighting

---

## 9. REFERENCES

1. Foley, J. D., van Dam, A., Feiner, S. K., & Hughes, J. F. (1995). Computer Graphics: Principles and Practice. Addison-Wesley.
2. Hearn, D., & Baker, M. P. (2010). Computer Graphics with OpenGL. Prentice Hall.
3. OpenGL Programming Guide: The Official Guide to Learning OpenGL. Addison-Wesley.
4. Mathematics for 3D Game Programming and Computer Graphics, Eric Lengyel.

---

**Laboratory Performed By:** [Your Name]  
**Date:** [Current Date]  
**Course:** Computer Graphics Laboratory  
**Institution:** [Your Institution]
