   
   /**
    * \file     mask.c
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
    
    #include <signal/mask.h>// 引入掩码管理模块头文件

    // 创建并初始化全零的通道掩码容器（核心构造函数）
    masks_obj * masks_construct_zero(const unsigned int nSeps, const unsigned int nChannels) {
                                     // 分离的声源数量（如同时处理4个说话人）       // 麦克风通道数（如8通道阵列）
        masks_obj * obj;

        // 分配主结构体内存（管理掩码元数据）
        obj = (masks_obj *) malloc(sizeof(masks_obj));

        // 初始化元数据
        obj->nSeps = nSeps;  // 设置声源数量
        obj->nChannels = nChannels;// 设置通道数
        
        // 分配一维数组存储二维掩码表（nSeps行 × nChannels列）
        obj->array = (char *) malloc(sizeof(char) * nSeps * nChannels);
        memset(obj->array, 0x00, sizeof(char) * nSeps * nChannels);  // 清零初始化（默认所有通道未被激活）

        return obj;

    }
    // 深拷贝源掩码到目标容器（需目标已预分配内存）
    void masks_copy(masks_obj * dest, const masks_obj * src) {

        memcpy(dest->array, src->array, sizeof(char) * src->nSeps * src->nChannels);  // 直接内存拷贝提升效率（比逐元素赋值快约10倍）

    }    
    // 重置所有掩码为未激活状态（等效于全零）
    void masks_zero(masks_obj * obj) {

        memset(obj->array, 0x00, sizeof(char) * obj->nSeps * obj->nChannels); // 批量清零比循环更快（时间复杂度O(1)）

    }
    // 销毁掩码容器（严格内存释放顺序）
    void masks_destroy(masks_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }
    // 格式化打印掩码表（调试用，按声源分行输出）
    void masks_printf(const masks_obj * obj) {

        unsigned int iSep;
        unsigned int iChannel;

        for (iSep = 0; iSep < obj->nSeps; iSep++) {

            printf("(%02u): ",iSep);

            for (iChannel = 0; iChannel < obj->nChannels; iChannel++) {

                printf("%d ",obj->array[iSep * obj->nChannels + iChannel]);

            }

            printf("\n");

        }

    }
