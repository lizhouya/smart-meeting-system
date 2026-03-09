
   /**
    * \file     area.c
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
    
    #include <signal/area.h>// 引入自定义头文件，声明结构体及函数接口

    /*------------------- areas_obj 多区域管理 -------------------*/
// 创建并初始化三维空间区域数据容器（全零初始化）
    areas_obj * areas_construct_zero(const unsigned int nPointsDiscrete, // 离散点数量（空间采样点）
        const unsigned int nResolutionsPerDiscrete, // 每个离散点的分辨率层级数（如频段/精度等级）
        const unsigned int nPairs) {                // 每层级的数据对数量（如麦克风对）

        areas_obj * obj;

        // 分配主结构体内存
        obj = (areas_obj *) malloc(sizeof(areas_obj));

        // 初始化元数据
        obj->nPointsDiscrete = nPointsDiscrete;
        obj->nResolutionsPerDiscrete = nResolutionsPerDiscrete;
        obj->nPairs = nPairs;

        // 分配三维数据存储空间（一维数组扁平化存储）
        obj->array = (float *) malloc(sizeof(float) * nPointsDiscrete * nResolutionsPerDiscrete * nPairs);
        // 清零初始化（避免噪声干扰算法）
        memset(obj->array, 0x00, sizeof(float) * nPointsDiscrete * nResolutionsPerDiscrete * nPairs);

        return obj;

    }

    // 销毁三维区域对象（反向初始化顺序释放内存）
    void areas_destroy(areas_obj * obj) {

        free((void *) obj->array);// 释放数据缓冲区
        free((void *) obj);// 释放主结构

    }

    // 格式化打印三维区域数据（调试用）
    void areas_printf(const areas_obj * obj) {

        unsigned int iPointDiscrete;
        unsigned int iResolutionPerDiscrete;
        unsigned int iPair;

          // 打印元数据
        printf("%u\n",obj->nPointsDiscrete);
        printf("%u\n",obj->nResolutionsPerDiscrete);
        printf("%u\n",obj->nPairs);

        // 遍历所有离散点、分辨率层级和数据对
        for (iPointDiscrete = 0; iPointDiscrete < obj->nPointsDiscrete; iPointDiscrete++) {

            // 打印当前离散点及分辨率层级的头部
            for (iResolutionPerDiscrete = 0; iResolutionPerDiscrete < obj->nResolutionsPerDiscrete; iResolutionPerDiscrete++) {

                printf("(%04u:%03u): ", iPointDiscrete, iResolutionPerDiscrete);

                 // 遍历当前层级的所有数据对
                for (iPair = 0; iPair < obj->nPairs; iPair++) {

                    printf("%1.1E ",obj->array[iPointDiscrete * (obj->nResolutionsPerDiscrete * obj->nPairs) + iResolutionPerDiscrete * obj->nPairs + iPair]);

                }

                printf("\n");

            }

        }

    }

    /*------------------- area_obj 单区域管理 -------------------*/
// 创建并初始化单区域数据容器（全零初始化）
    area_obj * area_construct_zero(const unsigned int nPairs) {

        area_obj * obj;        

        obj = (area_obj *) malloc(sizeof(area_obj));

        obj->nPairs = nPairs;

         // 分配一维数据存储空间（单区域数据对）
        obj->array = (float *) malloc(sizeof(float) * nPairs);
        memset(obj->array, 0x00, sizeof(float) * nPairs);

        return obj;

    }

    // 销毁单区域对象
    void area_destroy(area_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }

    // 格式化打印单区域数据（调试用）
    void area_printf(const area_obj * obj) {

        unsigned int iPair;

        for (iPair = 0; iPair < obj->nPairs; iPair++) {

            // 打印每对数据的索引及值（带符号三位小数）
            printf("(%03u): %+1.3f\n", iPair, obj->array[iPair]);

        }        

    }
