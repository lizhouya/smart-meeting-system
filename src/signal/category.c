
   /**
    * \file     category.c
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
    
    #include <signal/category.h>
    // 创建并初始化全零的分类标签容器（核心构造函数）
    categories_obj * categories_construct_zero(const unsigned int nSignals) {

        categories_obj * obj;

        // 分配主结构体内存（管理分类元数据）
        obj = (categories_obj *) malloc(sizeof(categories_obj));// 设置信号通道数（如麦克风阵列的通道数）

        // 初始化元数据
        obj->nSignals = nSignals;
        obj->array = (char *) malloc(sizeof(char) * nSignals);// 分配分类标签存储空间（一维字符数组）
        memset(obj->array, 0x00, sizeof(char) * nSignals);// 清零初始化（默认无分类标签）

        return obj;// 返回初始化完成的分类容器

    }

    void categories_destroy(categories_obj * obj) {// 销毁分类标签容器（严格释放顺序）

        free((void *) obj->array);// 释放标签数组
        free((void *) obj);// 释放主结构体

    }

    // 深拷贝分类标签数据（用于状态保存或算法备份）
    void categories_copy(categories_obj * dest, const categories_obj * src) {

        memcpy(dest->array, src->array, sizeof(char) * src->nSignals); // 直接内存拷贝（高效批量操作）

    }

    // 批量重置分类标签为未分类状态
    void categories_zero(categories_obj * obj) {

        memset(obj->array, 0x00, sizeof(char) * obj->nSignals);// 清零操作（比循环赋值更高效）

    }

    // 格式化打印分类标签（调试用）
    void categories_printf(const categories_obj * obj) {

        unsigned int iSignal;

        // 遍历所有信号通道
        for (iSignal = 0; iSignal < obj->nSignals; iSignal++) {

            printf("(%02u): %c\n",iSignal,obj->array[iSignal]);

        }

    }
