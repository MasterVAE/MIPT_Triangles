#pragma once

#include <cstdint>
#include <vector>

constexpr float epsilon = 1e-6f;

namespace Triangles{
    
    struct CanonicalEntry{
        uint8_t p_idx;
        uint8_t q_idx;
        uint8_t r_idx;
        uint8_t flip_normal; // bits is responsible to swap 
    };
    
    enum class Sign : uint8_t {
        Zero  = 0, //00
        Minus = 1, //01
        Plus  = 2  //10
    };

    inline Sign GetSign(float value) {
        if (value > epsilon) {
            return Sign::Plus;
        } else if (value < -epsilon) {
            return Sign::Minus;
        } else {
            return Sign::Zero;
        }
    }

    inline uint8_t MakeSignIndex(Sign& s0, Sign& s1, Sign& s2) {
        return static_cast<uint8_t>(
            static_cast<uint8_t>(s0) +
            3u * static_cast<uint8_t>(s1) +
            9u * static_cast<uint8_t>(s2)
        );
    }

    // Index = s0 + 3*s1 + 9*s2, where Zero=0, Minus=1, Plus=2
    inline constexpr CanonicalEntry canonical_form[27] = {
        {0, 1, 2, 0}, //  0: (0, 0, 0) -> Coplanar
        {0, 1, 2, 1}, //  1: (-, 0, 0)
        {0, 1, 2, 0}, //  2: (+, 0, 0)
        {1, 2, 0, 1}, //  3: (0, -, 0)
        {2, 0, 1, 0}, //  4: (-, -, 0)
        {0, 1, 2, 0}, //  5: (+, -, 0)
        {1, 2, 0, 0}, //  6: (0, +, 0)
        {1, 2, 0, 0}, //  7: (-, +, 0)
        {2, 0, 1, 1}, //  8: (+, +, 0)
        {2, 0, 1, 1}, //  9: (0, 0, -)
        {1, 2, 0, 0}, // 10: (-, 0, -)
        {0, 1, 2, 0}, // 11: (+, 0, -)
        {0, 1, 2, 0}, // 12: (0, -, -)
        {0, 1, 2, 0}, // 13: (-, -, -) -> Disjoint
        {0, 1, 2, 0}, // 14: (+, -, -)
        {1, 2, 0, 0}, // 15: (0, +, -)
        {1, 2, 0, 0}, // 16: (-, +, -)
        {2, 0, 1, 1}, // 17: (+, +, -)
        {2, 0, 1, 0}, // 18: (0, 0, +)
        {2, 0, 1, 0}, // 19: (-, 0, +)
        {1, 2, 0, 1}, // 20: (+, 0, +)
        {2, 0, 1, 0}, // 21: (0, -, +)
        {2, 0, 1, 0}, // 22: (-, -, +)
        {1, 2, 0, 1}, // 23: (+, -, +)
        {0, 1, 2, 1}, // 24: (0, +, +)
        {0, 1, 2, 1}, // 25: (-, +, +)
        {0, 1, 2, 0}  // 26: (+, +, +) -> Disjoint
    };

    struct Point3D_t {

        float x, y, z; 

        Point3D_t() = default;
        Point3D_t (float x, float y, float z) : x(x), y(y), z(z) {}

        void Valid() const {};
        void Equal() const {};

    };
    struct Line{
        Triangles::Point3D_t A, B;
    };
    
    struct Point2D_t {
        float coord_a, coord_b;

        Point2D_t() = default;
        Point2D_t (float a, float b) : coord_a(a), coord_b(b) {}
    };

    struct Vector_t {
            float coord_x, coord_y, coord_z; 

            Vector_t() = default; 
            Vector_t(float x, float y, float z) :coord_x(x), coord_y(y), coord_z(z) {}

            Vector_t(const Point3D_t & p1, const Point3D_t &p2) :
                coord_x(p2.x - p1.x),
                coord_y(p2.y - p1.y),
                coord_z(p2.z - p1.z) {}
    }; 

    struct Triangle3D_t {

        Point3D_t vertices[3];
        bool interception;

        std::vector<Line> interception_lines;

        Triangle3D_t(Point3D_t &p1, Point3D_t &p2, Point3D_t &p3,
                   const Vector_t& vec1, const Vector_t& vec2, 
                   const Vector_t &vec3) : vertices{p1, p2, p3},
                   interception(false) {}
    };

    struct Triangle2D_t {

        Point2D_t vertices[3];
        Triangle2D_t() = default;
    };

    struct Plane_t {

        Vector_t normal;
        float  distance;
    };

    inline Vector_t ComputeCrossProduct(const Vector_t& vec1, const Vector_t& vec2){

        return Vector_t (vec1.coord_y * vec2.coord_z - vec1.coord_z * vec2.coord_y,
                         vec1.coord_z * vec2.coord_x - vec1.coord_x * vec2.coord_z,
                         vec1.coord_x * vec2.coord_y - vec1.coord_y * vec2.coord_x);
    }

    inline float ComputeDotProduct(const Vector_t& vec1, const Vector_t& vec2){

        return (vec1.coord_x * vec2.coord_x +
                vec1.coord_y * vec2.coord_y +
                vec1.coord_z * vec2.coord_z);
    }

    inline float ComputeDeterminant(const Point3D_t& a, const Point3D_t& b, 
                                    const Point3D_t& c, const Point3D_t& d){
        Vector_t ab(a, b);
        Vector_t ac(a, c);
        Vector_t ad(a, d);
        
        Vector_t normal = ComputeCrossProduct(ab, ac);
        
        return ComputeDotProduct(normal, ad);
    }

    //NEED to think through architecture of functions 

    inline float Determinant2D(const Point2D_t& p1, const Point2D_t& q1, const Point2D_t& r1) {
        return (p1.coord_a - r1.coord_a) * (q1.coord_b - r1.coord_b)-
               (q1.coord_a - r1.coord_a) * (p1.coord_b - r1.coord_b);
    }

    Triangle2D_t Project3DToPlane(Point3D_t& p, Point3D_t& q, Point3D_t& r);
    void Vertex2DTransposition(Triangle2D_t& tri);
    void Vertex2DCyclicPermutation(Triangle3D_t& tri1, Triangle3D_t& tri2);
    uint32_t Define2DTriangleSign(Triangle2D_t& tri1,  Triangle2D_t& tri2);
    bool isTrianglesIntersect(const Triangle3D_t& tri1, const Triangle3D_t& tri2);
    bool DefineDeterminantSigns(const Triangle3D_t& tri1, const Triangle3D_t& tri2);
}

