#pragma once
#include <iostream>
#include <cmath>
#include <vector>
#include <cstdint>

constexpr float epsilon = 1e-6f;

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

namespace Triangles{

    struct Point3D_t {

        float x, y, z; 

        Point3D_t() = default;
        Point3D_t (float x, float y, float z) : x(x), y(y), z(z) {}

        void Valid() const {};
        void Equal() const {};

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
        Vector_t edge1, edge2, edge3;

        Triangle3D_t(Point3D_t &p1, Point3D_t &p2, Point3D_t &p3,
                   const Vector_t& vec1, const Vector_t& vec2, 
                   const Vector_t &vec3) : vertices{p1, p2, p3},
                   edge1(vec1), edge2(vec2), edge3(vec3) {}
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


    bool isTrianglesIntersect(){
        
    }

    void ProcessComplanalTriangles(const Triangle3D_t& tri1, const Triangle3D_t& tri2) {
        //CyclicVertexPermutation(tri1);
        //CyclicVertexPermutation(tri2);

    }
    


    bool DefineDeterminantSigns(const Triangle3D_t& tri1, const Triangle3D_t& tri2){
        //Intersaction of vertices tri2 with plane1

        float dist_p1 = ComputeDeterminant(tri2.vertices[0], tri2.vertices[1], 
                                           tri2.vertices[2], tri1.vertices[0]);
        float dist_q1 = ComputeDeterminant(tri2.vertices[0], tri2.vertices[1], 
                                           tri2.vertices[2], tri1.vertices[1]);
        float dist_r1 = ComputeDeterminant(tri2.vertices[0], tri2.vertices[1], 
                                           tri2.vertices[2], tri1.vertices[2]);

        //Intersaction of vertices tri1 with plane2

        float dist_p2 = ComputeDeterminant(tri1.vertices[0], tri1.vertices[1], 
                                           tri1.vertices[2], tri2.vertices[0]);
        float dist_q2 = ComputeDeterminant(tri1.vertices[0], tri1.vertices[1], 
                                           tri1.vertices[2], tri2.vertices[1]);
        float dist_r2 = ComputeDeterminant(tri1.vertices[0], tri1.vertices[1], 
                                           tri1.vertices[2], tri2.vertices[2]);

       Sign sign_p1 = GetSign(dist_p1);
       Sign sign_q1 = GetSign(dist_p1);
       Sign sign_r1 = GetSign(dist_r1);

       uint8_t mask1 = MakeSignIndex(sign_p1, sign_q1, sign_r1);
       const CanonicalEntry& entry1 = canonical_form[mask1];

       Sign sign_p2 = GetSign(dist_p1);
       Sign sign_q2 = GetSign(dist_p1);
       Sign sign_r2 = GetSign(dist_r1);

       uint8_t mask2 = MakeSignIndex(sign_p2, sign_q2, sign_r2);
       const CanonicalEntry& entry2 = canonical_form[mask2];

      if (mask1 == 0 || mask2 == 0) {
            ProcessComplanalTriangles(tri1, tri2);
            return false;
       }

       if (mask1 == 13 || mask2 == 26) return false;
       if (mask2 == 13 || mask2 == 26) return false;
        
       uint8_t q1_idx = entry1.q_idx;
       uint8_t r1_idx = entry1.r_idx;
       
       if (entry1.flip_normal != 0.f) {
            std::swap(q1_idx, r1_idx);
       }

       uint8_t q2_idx = entry2.q_idx;
       uint8_t r2_idx = entry2.r_idx;
       
       if (entry1.flip_normal != 0.f) {
            std::swap(q2_idx, r2_idx);
       }

       const Point3D_t& p1 = tri1.vertices[entry1.p_idx];
       const Point3D_t& q1 = tri1.vertices[q1_idx];
       const Point3D_t& r1 = tri1.vertices[r1_idx];

       const Point3D_t& p2 = tri2.vertices[entry2.p_idx];
       const Point3D_t& q2 = tri2.vertices[q2_idx];
       const Point3D_t& r2 = tri2.vertices[r2_idx];

       float overlap_predicate1 = ComputeDeterminant(p1, q1, p2, q2);
       float overlap_predicate2 = ComputeDeterminant(p1, r1, r2, p2);

       if (overlap_predicate1 <= epsilon && overlap_predicate2 <= epsilon) {
            return true;
       }   
    }

    float Determinant2D(const Point2D_t& p1, const Point2D_t& q1, const Point2D_t& r1) {
        return (p1.coord_a - r1.coord_a) * (q1.coord_b - r1.coord_b)-
               (q1.coord_a - r1.coord_a) * (p1.coord_b - r1.coord_b);
    }
    
    Triangle2D_t Project3DToPlane(Point3D_t& p, Point3D_t& q, Point3D_t& r){

        Vector_t pq(p, q);
        Vector_t pr(p, r);

        Vector_t normal = ComputeCrossProduct(pq, pr);
        
        if ((std::abs(normal.coord_x) >= std::abs(normal.coord_y)) &&
            (std::abs(normal.coord_x) >= std::abs(normal.coord_z))) {
            //ZY
            return Triangle2D_t {
                Point2D_t {p.y, p.z}, 
                Point2D_t {q.y, q.z},
                Point2D_t {r.y, r.z}
            };  
        } else if(std::abs(normal.coord_y) >= std::abs(normal.coord_z)) {
            //XZ
            return Triangle2D_t {
                Point2D_t {p.x, p.z}, 
                Point2D_t {q.x, q.z},
                Point2D_t {r.x, r.z}
            };
        } else {
            //XY
            return Triangle2D_t {
                Point2D_t {p.x, p.y},
                Point2D_t {q.x, q.y},
                Point2D_t {r.x, r.y}  
            };
        }
    }
    void Vertex2DTransposition(Triangle2D_t& tri) {
        
        if (Determinant2D(tri.vertices[0], tri.vertices[1], tri.vertices[2]) < 0.0f) {
            std::swap(tri.vertices[1], tri.vertices[2]);
        }
    }

    void Vertex2DCyclicPermutation(Triangle3D_t& tri1, Triangle3D_t& tri2){
        Point3D_t p1 = tri1.vertices[0];
        Point3D_t q1 = tri1.vertices[1];
        Point3D_t r1 = tri1.vertices[2];

        Triangle2D_t projected_tri1 = Project3DToPlane(p1, q1, r1);
        Vertex2DTransposition(projected_tri1);

        Point3D_t p2 = tri2.vertices[0];
        Point3D_t q2 = tri2.vertices[1];
        Point3D_t r2 = tri2.vertices[2];

        Triangle2D_t projected_tri2 = Project3DToPlane(p2, q2, r2);
        Vertex2DTransposition(projected_tri2);

        uint32_t sign_bit_mask1 = Define2DTriangleSign(projected_tri1, projected_tri2);
        uint32_t sign_bit_mask2 = Define2DTriangleSign(projected_tri2, projected_tri1);
    }
    
    uint32_t Define2DTriangleSign(Triangle2D_t& tri1,  Triangle2D_t& tri2) {
        Point2D_t p1 = tri1.vertices[0];
        Point2D_t p2 = tri2.vertices[0], q2 = tri2.vertices[1], r2 = tri2.vertices[2];

        float det1 = Determinant2D(p2, q2, p1);
        float det2 = Determinant2D(p2, r2, p1);
        float det3 = Determinant2D(q2, r2, p1);

        uint32_t sign_bit_mask = (det1 > 0.0f) | ((det2 > 0.0f) << 1) | ((det3 > 0.0f) << 2);
        return sign_bit_mask;
    }

}