   
   /**
    * \file     target.c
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
    
    #include <signal/target.h>// 引入目标管理模块头文件

    // 创建并初始化全零的目标容器（核心构造函数）
    targets_obj * targets_construct_zero(
        const unsigned int nTargets) { // 目标数量（需跟踪的声源数）

        targets_obj * obj;
        unsigned int iTarget;
        // 分配主结构体内存（管理目标元数据）
        obj = (targets_obj *) malloc(sizeof(targets_obj));

        obj->nTargets = nTargets;// 设置目标总数
        
        // 分配标签数组内存（每个目标对应一个字符串标签）
        obj->tags = (char **) malloc(sizeof(char *) * nTargets);

        for (iTarget = 0; iTarget < nTargets; iTarget++) {

            obj->tags[iTarget] = (char *) malloc(sizeof(char) * 256);// 每个标签最多255字符
            strcpy(obj->tags[iTarget], "");// 初始化为空字符串

        }
         // 分配三维坐标数组（扁平化存储：nTargets×3，每个目标存储x,y,z坐标）
        obj->array = (float *) malloc(sizeof(float) * 3 * nTargets);
        memset(obj->array, 0x00, sizeof(float) * 3 * nTargets);// 清零初始化

        return obj;

    }
    // 销毁目标容器（严格内存释放顺序）
    void targets_destroy(targets_obj * obj) {

        unsigned int iTarget;
        // 释放每个目标的标签内存
        for (iTarget = 0; iTarget < obj->nTargets; iTarget++) {
            free((void *) obj->tags[iTarget]);
        }
        free((void *) obj->tags);

        free((void *) obj->array);
        free((void *) obj);

    }
    // 深拷贝目标容器（生成完全独立的数据副本）
    targets_obj * targets_clone(const targets_obj * obj) {

        targets_obj * clone;
        unsigned int iTarget;
        // 分配新结构体内存并复制元数据
        clone = (targets_obj *) malloc(sizeof(targets_obj));

        clone->nTargets = obj->nTargets;
        // 复制坐标数据（内存级拷贝）
        clone->array = (float *) malloc(sizeof(float) * 3 * obj->nTargets);
        memcpy(clone->array, obj->array, sizeof(float) * 3 * obj->nTargets);
        // 分配并复制标签数据（字符串级拷贝）
        clone->tags = (char **) malloc(sizeof(char *) * obj->nTargets);

        for (iTarget = 0; iTarget < obj->nTargets; iTarget++) {

            clone->tags[iTarget] = (char *) malloc(sizeof(char) * 256);
            strcpy(clone->tags[iTarget], obj->tags[iTarget]);
            
        }

        return clone;

    }
    // 拷贝目标数据到目标容器（要求目标已预分配内存）
    void targets_copy(targets_obj * dest, const targets_obj * src) {

        unsigned int iTarget;

        dest->nTargets = src->nTargets;
        memcpy(dest->array, src->array, sizeof(float) * 3 * src->nTargets);
        
        for (iTarget = 0; iTarget < src->nTargets; iTarget++) {

            strcpy(dest->tags[iTarget], src->tags[iTarget]);

        }

    }
    // 重置目标数据（坐标清零，标签置空）
    void targets_zero(targets_obj * obj) {

        unsigned int iTarget;

        memset(obj->array, 0x00, sizeof(float) * 3 * obj->nTargets);
        
        for (iTarget = 0; iTarget < obj->nTargets; iTarget++) {
            
            strcpy(obj->tags[iTarget], "");

        }

    }
    // 格式化打印目标信息（调试用，按目标分行输出）
    void targets_printf(const targets_obj * obj) {

        unsigned int iTarget;

        for (iTarget = 0; iTarget < obj->nTargets; iTarget++) {

            printf("[%s]: %+1.3f %+1.3f %+1.3f\n",
                   obj->tags[iTarget],
                   obj->array[iTarget * 3 + 0],
                   obj->array[iTarget * 3 + 1],
                   obj->array[iTarget * 3 + 2]);
            
        }

    }
