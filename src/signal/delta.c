
   /**
    * \file     delta.c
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

    #include <signal/delta.h>// 引入时间差处理模块头文件

    // 创建并初始化全零的时间差数据容器（核心构造函数）
    deltas_obj * deltas_construct_zero(const unsigned int nPairs) {

        deltas_obj * obj;

        // 分配主结构体内存（管理时间差元数据）
        obj = (deltas_obj *) malloc(sizeof(deltas_obj));

         // 初始化元数据
        obj->nPairs = nPairs;// 设置信号对数（如麦克风对数量）

        // 分配一维存储空间（存储每对信号的时间差）
        obj->array = (unsigned int *) malloc(sizeof(unsigned int) * nPairs);
        // 清零初始化（默认无时间差）
        memset(obj->array, 0x00, sizeof(unsigned int) * nPairs);

        return obj;

    }

    // 深拷贝时间差数据容器（用于状态保存或线程安全操作）
    deltas_obj * deltas_clone(const deltas_obj * obj) {

        deltas_obj * clone;

        clone = (deltas_obj *) malloc(sizeof(deltas_obj));   // 分配新结构体内存

        clone->nPairs = obj->nPairs; // 复制元数据

         // 分配并拷贝数据
        clone->array = (unsigned int *) malloc(sizeof(unsigned int) * obj->nPairs);
        memcpy(clone->array, obj->array, sizeof(unsigned int) * obj->nPairs);

        return clone;// 返回克隆后的副本

    }

    // 销毁时间差容器（严格内存释放顺序）
    void deltas_destroy(deltas_obj * obj) {

        free((void *) obj->array);// 释放数据数组
        free((void *) obj);// 释放主结构体

    }

    // 格式化打印时间差数据（调试用）
    void deltas_printf(const deltas_obj * obj) {

        unsigned int iPair;

        // 遍历所有信号对
        for (iPair = 0; iPair < obj->nPairs; iPair++) {
             // 打印信号对索引及对应时间差（十进制对齐）
            printf("(%02u): %02u\n",iPair,obj->array[iPair]);

        }

    }
