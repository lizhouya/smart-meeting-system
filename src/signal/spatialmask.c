   
   /**
    * \file     spatialmask.c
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
    
    #include <signal/spatialmask.h> // 引入空间掩码管理模块头文件

    // 创建并初始化全零的空间掩码对象（核心构造函数）
    spatialmasks_obj * spatialmasks_construct_zero(const unsigned int nPoints, const unsigned int nPairs) {
                                                                    // 空间点数量（如声源候选位置数）   // 麦克风对数量（全局配置的麦克风对数）
        spatialmasks_obj * obj;
         // 分配主结构体内存（管理掩码元数据）
        obj = (spatialmasks_obj *) malloc(sizeof(spatialmasks_obj));
        // 初始化元数据
        obj->nPoints = nPoints;
        obj->nPairs = nPairs;
         // 分配二维掩码矩阵（扁平化存储：nPoints行×nPairs列）
        obj->array = (char *) malloc(sizeof(char) * nPoints * nPairs);
        memset(obj->array, 0x00, sizeof(char) * nPoints * nPairs);

        return obj;

    }
    // 深拷贝空间掩码对象（生成完全独立的数据副本）
    spatialmasks_obj * spatialmasks_clone(const spatialmasks_obj * obj) {

        spatialmasks_obj * clone;
         // 分配新结构体内存并复制元数据
        clone = (spatialmasks_obj *) malloc(sizeof(spatialmasks_obj));

        clone->nPoints = obj->nPoints;
        clone->nPairs = obj->nPairs;
        // 分配并拷贝掩码数据（内存级复制确保隔离性）
        clone->array = (char *) malloc(sizeof(char) * obj->nPoints * obj->nPairs);
        memcpy(clone->array, obj->array, sizeof(char) * obj->nPoints * obj->nPairs);

        return clone;

    }
    // 销毁空间掩码对象（严格内存释放顺序）
    void spatialmasks_destroy(spatialmasks_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }
    // 格式化打印空间掩码数据（调试用，按空间点分行输出） 
    void spatialmasks_printf(const spatialmasks_obj * obj) {

        unsigned int iPoint;
        unsigned int iPair;

        for (iPoint = 0; iPoint < obj->nPoints; iPoint++) {

            printf("(%04u): ",iPoint);

            for (iPair = 0; iPair < obj->nPairs; iPair++) {

                if (obj->array[iPoint * obj->nPairs + iPair] != 0x00) {

                    printf("1");

                }
                else {

                    printf("0");

                }

            }

            printf("\n");            

        }

    }
