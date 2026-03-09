   
   /**
    * \file     triangle.c
    * \author   François Grondin <francois.grondin2@usherbrooke.ca>
    * \version  2.0
    * \date     2018-03-18
    * \copyright
    *
    * Permission is hereby granted, free of charge, to any person obtaining
    * a copy of this software and associated documentation files (the
    * "Software"), to deal in the Software without restriction, including
    * without limitation the rights to use, copy, modify, merge, publish,
    * distribute, sublicense, and/or sell copies of the Software, and to
    * permit persons to whom the Software is furnished to do so, subject to
    * the following conditions:
    *
    * The above copyright notice and this permission notice shall be
    * included in all copies or substantial portions of the Software.
    *
    * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
    * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
    * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
    * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
    * LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION
    * OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
    * WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
    *
    */
    
    #include <signal/triangle.h>// 引入三角形数据结构头文件

    // 构造函数：创建并初始化全零的三角形对象
    triangles_obj * triangles_construct_zero(const unsigned int nTriangles) {

        triangles_obj * obj;

        // 分配主结构体内存
        obj = (triangles_obj *) malloc(sizeof(triangles_obj));

        // 初始化元数据
        obj->nTriangles = nTriangles;// 设置三角形总数
        // 分配并初始化三角形顶点数组（每个三角形存储9个float，表示3个三维顶点）
        obj->array = (float *) malloc(sizeof(float) * nTriangles * 9);
        // 存在问题：memset的第三个参数应为字节数，当前写法会导致初始化错误
        memset(obj->array, nTriangles * 9, sizeof(float));

        return obj;

    }

    // 析构函数：销毁三角形对象并释放内存
    void triangles_destroy(triangles_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }

    // 调试函数：格式化打印所有三角形的顶点坐标
    void triangles_printf(const triangles_obj * obj) {

        unsigned int iTriangle;

        // 遍历所有三角形，输出每个三角形的3个顶点坐标（三维）
        for (iTriangle = 0; iTriangle < obj->nTriangles; iTriangle++) {

            printf("(%04u): (%+1.3f,%+1.3f,%+1.3f) - (%+1.3f,%+1.3f,%+1.3f) - (%+1.3f,%+1.3f,%+1.3f)\n",
                   iTriangle,
                   obj->array[iTriangle * 9 + 0],
                   obj->array[iTriangle * 9 + 1],
                   obj->array[iTriangle * 9 + 2],
                   obj->array[iTriangle * 9 + 3],
                   obj->array[iTriangle * 9 + 4],
                   obj->array[iTriangle * 9 + 5],
                   obj->array[iTriangle * 9 + 6],
                   obj->array[iTriangle * 9 + 7],
                   obj->array[iTriangle * 9 + 8]);

        }

    }
