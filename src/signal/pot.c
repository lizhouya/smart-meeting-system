   
   /**
    * \file     pot.c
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
    
    #include <signal/pot.h>// 引入潜在声源管理模块头文件

    // 创建并初始化全零的潜在声源容器（核心构造函数）
    pots_obj * pots_construct_zero(const unsigned int nPots) {
                                                      // 潜在声源数量（候选声源数量）
        pots_obj * obj;

        // 分配主结构体内存（管理声源元数据）
        obj = (pots_obj *) malloc(sizeof(pots_obj));

         // 初始化元数据
        obj->nPots = nPots;
        // 分配一维数组存储声源参数（每声源4个浮点数，如坐标+能量）
        obj->array = (float *) malloc(sizeof(float) * 4 * nPots);
        memset(obj->array, 0x00, sizeof(float) * 4 * nPots);// 清零初始化（默认所有参数为0）

        return obj;

    }

    // 深拷贝声源容器（生成完全独立的数据副本）
    pots_obj * pots_clone(const pots_obj * obj) {

      pots_obj * clone;

       // 分配新结构体内存并复制元数据
      clone = (pots_obj *) malloc(sizeof(pots_obj));

      clone->nPots = obj->nPots; // 复制声源数量
      // 分配并拷贝声源参数数据（内存级复制确保隔离性）
      clone->array = (float *) malloc(sizeof(float) * 4 * obj->nPots);
      memcpy(clone->array, obj->array, sizeof(float) * 4 * obj->nPots);

      return clone;

    }

    // 拷贝声源数据到目标容器（要求目标已预分配内存）
    void pots_copy(pots_obj * dest, const pots_obj * src) {

      dest->nPots = src->nPots;

      memcpy(dest->array, src->array, sizeof(float) * 4 * src->nPots);

    }

    // 重置声源容器（清空所有参数，但保留内存分配）
    void pots_zero(pots_obj * obj) {

      obj->nPots = 0;
      memset(obj->array, 0x00, sizeof(float) * 4 * obj->nPots);

    }

    // 销毁声源容器（严格内存释放顺序）
    void pots_destroy(pots_obj * obj) {

        free((void *) obj->array);
        free((void *) obj);

    }

    // 格式化打印所有声源参数（调试用，按索引分行输出）
    void pots_printf(const pots_obj * obj) {

        unsigned int iPot;

        for (iPot = 0; iPot < obj->nPots; iPot++) {

            printf("(%02u): %+1.3f %+1.3f %+1.3f %+1.3f\n",
                   iPot,
                   obj->array[iPot * 4 + 0],
                   obj->array[iPot * 4 + 1],
                   obj->array[iPot * 4 + 2],
                   obj->array[iPot * 4 + 3]);
            
        }

    }
