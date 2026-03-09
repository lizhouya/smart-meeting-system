
   /**
    * \file     assignation.c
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
    
    #include <signal/assignation.h>// 引入头文件，声明结构体和接口

    // 创建并初始化全零的分配数据容器（核心构造函数）
    assignations_obj * assignations_construct_zero(
        const unsigned int nAssignations,// 分配数量（如声源跟踪目标数）
         const unsigned int nPots) {// 容器数量（每个分配的关联数据维度）

    	assignations_obj * obj;

        // 分配主结构体内存（管理分配元数据）
        obj = (assignations_obj *) malloc(sizeof(assignations_obj));

        // 初始化元数据
        obj->nAssignations = nAssignations;// 设置总分配数（如同时跟踪的声源数）
        obj->nPots = nPots; // 设置每个分配的关联容器数（如麦克风对数量）
        obj->array = (signed int *) malloc(sizeof(signed int) * nAssignations * nPots);// 分配二维数据存储空间（一维数组模拟二维）
        memset(obj->array, 0x00, nAssignations * nPots * sizeof(signed int));// 清零初始化（避免脏数据干扰算法）

    	return obj;// 返回初始化完成的数据容器

    }

    // 销毁分配数据容器（严格反向释放顺序）
    void assignations_destroy(assignations_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }

    // 格式化打印分配数据（调试用）
    void assignations_printf(const assignations_obj * obj) {

        unsigned int iAssignation;
        unsigned int iPot;

         // 遍历所有分配和关联容器
        for (iAssignation = 0; iAssignation < obj->nAssignations; iAssignation++) {

            for (iPot = 0; iPot < obj->nPots; iPot++) {

                printf("%+01d ",obj->array[iAssignation * obj->nPots + iPot]);

            }

            printf("\n");

        }

    }
