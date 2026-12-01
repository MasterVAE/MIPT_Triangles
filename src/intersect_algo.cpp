#include "intersect_algo.hpp"
#include <cmath>

namespace Triangles {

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
    bool isTrianglesIntersect(const Triangle3D_t& tri1,  const Triangle3D_t& tri2){
        DefineDeterminantSigns(tri1, tri2);
        
    }
    
    bool ProcessComplanalTriangles(const Triangle2D_t& tri1,  const Triangle2D_t& tri2){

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
            //ProcessComplanalTriangles(tri1, tri2);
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
    
};