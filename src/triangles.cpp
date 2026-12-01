#include <random>

#include "triangles.hpp"
#include "intersect_algo.hpp"

void GenerateTriangles(TrianglesData& data, size_t number) {
    auto& triangles = data.GetTriangles();
    triangles.reserve(number);

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<double> dis(0.0, 1.0);

    for (size_t i = 0; i < number; ++i)
    {
        Point v1(dis(gen), dis(gen), dis(gen));
        Point v2(dis(gen), dis(gen), dis(gen));
        Point v3(dis(gen), dis(gen), dis(gen));

        triangles.emplace_back(v1, v2, v3);
    }
}

void InterceptTriangles(TrianglesData& data) {
    for(int i = 0; i < data.GetTriangles().size(); ++i) {
        for(int j = i + 1; j < data.GetTriangles().size(); ++j) {
            Triangles::Point3D_t p1(data.GetTriangles()[i].vertices[0].x, data.GetTriangles()[i].vertices[0].y, data.GetTriangles()[i].vertices[0].z);
            Triangles::Point3D_t q1(data.GetTriangles()[i].vertices[1].x, data.GetTriangles()[i].vertices[1].y, data.GetTriangles()[i].vertices[1].z);
            Triangles::Point3D_t r1(data.GetTriangles()[i].vertices[2].x, data.GetTriangles()[i].vertices[2].y, data.GetTriangles()[i].vertices[2].z);
            Triangles::Point3D_t p2(data.GetTriangles()[j].vertices[0].x, data.GetTriangles()[j].vertices[0].y, data.GetTriangles()[j].vertices[0].z);
            Triangles::Point3D_t q2(data.GetTriangles()[j].vertices[1].x, data.GetTriangles()[j].vertices[1].y, data.GetTriangles()[j].vertices[1].z);
            Triangles::Point3D_t r2(data.GetTriangles()[j].vertices[2].x, data.GetTriangles()[j].vertices[2].y, data.GetTriangles()[j].vertices[2].z);
            Triangles::Triangle3D_t tr1(p1, q1, r1, Triangles::Vector_t(p1, q1), Triangles::Vector_t(p1, r1), Triangles::Vector_t(q1, r1));
            Triangles::Triangle3D_t tr2(p2, q2, r2, Triangles::Vector_t(p2, q2), Triangles::Vector_t(p2, r2), Triangles::Vector_t(q2, r2));

            bool is_intercepted = Triangles::DefineDeterminantSigns(tr1, tr2);
            if(is_intercepted) {
                data.GetTriangles()[i].interception = true;
                data.GetTriangles()[j].interception = true;
            }
        }
    }
}