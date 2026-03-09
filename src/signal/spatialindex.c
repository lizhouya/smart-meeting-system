   
   /**
    * \file     spatialindex.c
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

    #include <signal/spatialindex.h>// 引入空间索引管理模块头文件

    // 创建并初始化全零的空间索引对象（核心构造函数）
    spatialindexes_obj * spatialindexes_construct_zero(const unsigned int nPoints, const unsigned int nPairs) {
                                                                        // 空间点数量（如声源候选位置数）   // 每个点关联的最大麦克风对数
        spatialindexes_obj * obj;
          // 分配主结构体内存（管理索引元数据）
        obj = (spatialindexes_obj *) malloc(sizeof(spatialindexes_obj));
         // 初始化元数据
        obj->nPoints = nPoints;// 设置空间点总数
        obj->nPairs = nPairs; // 设置每点最大关联对数
        // 分配二维索引数组（扁平化存储：nPoints行×nPairs列）
        obj->array = (unsigned int *) malloc(sizeof(unsigned int) * nPoints * nPairs);
        memset(obj->array, 0x00, sizeof(unsigned int) * nPoints * nPairs);// 清零初始化
        // 分配计数数组（记录每个点实际关联的对数）
        obj->count = (unsigned int *) malloc(sizeof(unsigned int) * nPoints);
        memset(obj->count, 0x00, sizeof(unsigned int) * nPoints);    // 清零初始化

        return obj;

    }
    // 深拷贝空间索引对象（生成完全独立的数据副本）
    spatialindexes_obj * spatialindexes_clone(const spatialindexes_obj * obj) {

        spatialindexes_obj * clone;
         // 分配新结构体内存并复制元数据
        clone = (spatialindexes_obj *) malloc(sizeof(spatialindexes_obj));

        clone->nPoints = obj->nPoints;// 复制空间点数
        clone->nPairs = obj->nPairs;// 复制最大关联对数
        // 分配并拷贝索引数据（内存级复制确保隔离性）
        clone->array = (unsigned int *) malloc(sizeof(unsigned int) * obj->nPoints * obj->nPairs);
        memcpy(clone->array, obj->array, sizeof(unsigned int) * obj->nPoints * obj->nPairs);
         // 分配并拷贝计数数据
        clone->count = (unsigned int *) malloc(sizeof(unsigned int) * obj->nPoints);
        memcpy(clone->count, obj->count, sizeof(unsigned int) * obj->nPoints);

        return clone;

    }
    // 销毁空间索引对象（严格内存释放顺序）
    void spatialindexes_destroy(spatialindexes_obj * obj) {

        free((void *) obj->array);
        free((void *) obj->count);

        free((void *) obj);

    }
    // 格式化打印空间索引数据（调试用，按空间点分行输出）
    void spatialindexes_printf(const spatialindexes_obj * obj) {

        unsigned int iPoint;
        unsigned int iPair;

        for (iPoint = 0; iPoint < obj->nPoints; iPoint++) {

            printf("(%04u): ",iPoint);

            if (obj->count[iPoint] > 0) {

                for (iPair = 0; iPair < obj->count[iPoint]; iPair++) {

                    printf("%03u ",obj->array[iPoint * obj->nPairs + iPair]);

                }

            }
            else {

                printf("-");

            }

            printf("\n");

        }

    }
