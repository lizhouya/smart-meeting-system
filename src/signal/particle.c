   
   /**
    * \file     particle.c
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
    
    #include <signal/particle.h>// 引入粒子系统模块头文件
    
    // 创建并初始化全零的粒子对象（核心构造函数）
    particles_obj * particles_construct_zero(const unsigned int nParticles) {

        particles_obj * obj;

         // 分配主结构体内存（管理粒子元数据）
        obj = (particles_obj *) malloc(sizeof(particles_obj));

        obj->nParticles = nParticles;// 设置粒子总数

         // 分配粒子属性数组（每粒子7个浮点参数：x,y,z坐标 + vx,vy,vz速度 + 权重w）
        obj->array = (float *) malloc(sizeof(float) * 7 * nParticles);
        memset(obj->array, 0x00, sizeof(float) * 7 * nParticles);

        // 分配粒子状态数组（标记粒子的活跃/失效状态，如0=休眠，1=活跃）
        obj->state = (unsigned char *) malloc(sizeof(unsigned char) * nParticles);
        memset(obj->state, 0x00, sizeof(unsigned char) * nParticles);

        return obj;

    }

    // 销毁粒子对象（严格内存释放顺序）
    void particles_destroy(particles_obj * obj) {

        free((void *) obj->array);
        free((void *) obj->state);
        free((void *) obj);

    }

    // 格式化打印所有粒子信息（调试用）
    void particles_printf(const particles_obj * obj) {

        unsigned int iParticle;

         // 遍历所有粒子并打印属性
        for (iParticle = 0; iParticle < obj->nParticles; iParticle++) {

            // 输出格式：索引 | 位置(x,y,z) | 速度(vx,vy,vz) | 权重w | 状态s
            printf("(%04u): x = (%+1.3f,%+1.3f,%+1.3f), v = (%+1.3f,%+1.3f,%+1.3f), w = %1.5f, s = %u\n",
                   iParticle,
                   obj->array[iParticle * 7 + 0],
                   obj->array[iParticle * 7 + 1],
                   obj->array[iParticle * 7 + 2],
                   obj->array[iParticle * 7 + 3],
                   obj->array[iParticle * 7 + 4],
                   obj->array[iParticle * 7 + 5],
                   obj->array[iParticle * 7 + 6],
                   obj->state[iParticle]);

        }

    }
