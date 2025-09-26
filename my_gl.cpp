#include "my_gl.h"
#include <algorithm>
#include <iostream>

extern Mat<float, 4, 4> ViewportMatrix;

void lookat(Mat<float, 4, 4>& ViewMatrix, Vec3<float>& eye, Vec3<float>& center, Vec3<float>& up)
{
    Vec3<float> n = (center - eye).normalize();
    Vec3<float> l = up.cross(n).normalize();
    Vec3<float> m = n.cross(l).normalize();

    //std::cout << "n: " << n << " l: " << l << " m: " << m << std::endl;


    //Vec3<float> n = Vec3<float>(0,0,1);
    //Vec3<float> l = Vec3<float>(1, 0, 0);
    //Vec3<float> m = Vec3<float>(0, 1, 0);


    ViewMatrix = Mat<float, 4, 4>{
        {{l.x,l.y,l.z,0},
        {m.x,m.y,m.z,0},
        {n.x,n.y,n.z,0},
        {0,0,0,1}} }
        *
        Mat<float, 4, 4>{{
            {1, 0, 0, -center.x},
            { 0,1,0,-center.y },
            { 0,0,1,-center.z },
            { 0,0,0,1 }}};



}

void perspective(Mat<float, 4, 4>& Perspective, const float f,int width,int  height) {
    Perspective = { {{1,0,0,0}, {0,1,0,0}, {0,0,1,0}, {0,0, -1 / f,1}} };
}


void viewport(Mat<float, 4, 4>& Viewport, const int x, const int y, const int w, const int h) {
    Viewport = { {
        {w / 2.f , 0     , 0, x + w / 2.f},
        {0      , h / 2.f, 0, y + h / 2.f},
        {0      ,0      , 1, 0},
        {0      ,0      , 0, 1}
    } };
}

float signed_triangle_area(int ax, int ay, int bx, int by, int cx, int cy) {
    return .5 * ((by - ay) * (bx + ax) + (cy - by) * (cx + bx) + (ay - cy) * (ax + cx));
}




void rasterize(Triangle clip ,IShader& shader, TGAImage& image, TGAImage& z_buff)
{
    Vec4f ndc[3] = { clip[0] / clip[0].w, clip[1] / clip[1].w, clip[2] / clip[2].w };  // normalized device coordinates

    Mat<float, 4, 1> ndc_mat1 = { {ndc[0].x},{ndc[0].y},{ndc[0].z},{ndc[0].w} };
    Mat<float, 4, 1> ndc_mat2 = { {ndc[1].x},{ndc[1].y},{ndc[1].z},{ndc[1].w} };
    Mat<float, 4, 1> ndc_mat3 = { {ndc[2].x},{ndc[2].y},{ndc[2].z},{ndc[2].w} };



    //std::cout << ndc_mat1(0,0) << ' ' << ndc_mat1(1, 0) << ' ' << ndc_mat1(2, 0) << ' ' << ndc_mat1(3, 0) << std::endl;
 
    //std
    //cout << 


    Vec2f t1 = Vec2f((ViewportMatrix * ndc_mat1)(0, 0), (ViewportMatrix * ndc_mat1)(1, 0));
    Vec2f t2 = Vec2f((ViewportMatrix * ndc_mat2)(0, 0), (ViewportMatrix * ndc_mat2)(1, 0));
    Vec2f t3 = Vec2f((ViewportMatrix * ndc_mat3)(0, 0), (ViewportMatrix * ndc_mat3)(1, 0));


    Vec2f screen[3] = { t1,t2,t3}; // screen coordinates


    Mat<float, 3, 3> ABC = { { {screen[0].x, screen[0].y, 1.}, {screen[1].x, screen[1].y, 1.}, {screen[2].x, screen[2].y, 1.} } };
    float total_area = signed_triangle_area(screen[0].x, screen[0].y, screen[1].x, screen[1].y, screen[2].x, screen[2].y);
    if (total_area < 1) return; // backface culling + discarding triangles that cover less than a pixel



    int bbminx = std::min(std::min(screen[0].x, screen[1].x), screen[2].x); // bounding box for the triangle
    int bbminy = std::min(std::min(screen[0].y, screen[1].y), screen[2].y); // defined by its top left and bottom right corners
    int bbmaxx = std::max(std::max(screen[0].x, screen[1].x), screen[2].x);
    int bbmaxy = std::max(std::max(screen[0].y, screen[1].y), screen[2].y);

#pragma omp parallel for
    for (int x = bbminx; x <= bbmaxx; x++) {
        for (int y = bbminy; y <= bbmaxy; y++) {
            float alpha = signed_triangle_area(x, y, screen[1].x, screen[1].y, screen[2].x, screen[2].y) / total_area;
            float beta = signed_triangle_area(x, y, screen[2].x, screen[2].y, screen[0].x, screen[0].y) / total_area;
            float gamma = signed_triangle_area(x, y, screen[0].x, screen[0].y, screen[1].x, screen[1].y) / total_area;
            if (alpha < 0 || beta < 0 || gamma < 0) continue; // negative barycentric coordinate => the pixel is outside the triangle

            float z = static_cast<float>(alpha * ndc[0].z + beta * ndc[1].z + gamma * ndc[2].z);

            float z_value = (z + 1) * (255 / 2.0);

            //std::cout << "================" << std::endl;
            //std::cout << alpha << ' ' << beta << ' ' << gamma << std::endl;
            //std::cout << a.z << ' ' << b.z << ' ' << c.z << std::endl;
            //std::cout << z_value << std::endl;

            if (z_value <= z_buff.get(x, y)[0]) continue;

            z_buff.set(x, y, TGAColor(z_value, z_value, z_value, 255));

            image.set(x, y, shader.color);
        }
    }

    //line(a.x, a.y, b.x, b.y, image, green);
    //line(b.x, b.y, c.x, c.y, image, green);
    //line(c.x, c.y, a.x, a.y, image, red);
}





void line(int ax, int ay, int bx, int by, TGAImage& framebuffer, TGAColor color)
{
    bool steep = false;

    if (std::abs(by - ay) > std::abs(bx - ax))
    {
        std::swap(ax, ay);
        std::swap(bx, by);
        steep = true;
    }

    if (ax > bx)
    {
        std::swap(ax, bx);
        std::swap(ay, by);
    }

    int y = ay;
    int ierror = 0;
    for (int x = ax; x <= bx; x++) {
        if (steep)
            framebuffer.set(y, x, color);
        else
            framebuffer.set(x, y, color);
        ierror += 2 * std::abs(by - ay);
        y += (by > ay ? 1 : -1) * (ierror > bx - ax);
        ierror -= 2 * (bx - ax) * (ierror > bx - ax);
    }
}