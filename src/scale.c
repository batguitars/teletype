#include "scale.h"


void init_cal_data(cal_data_t* data) {
    if (!data) { return; }

    data->p_min = 0;
    data->p_max = 16383;
    data->i_min = 0;
    data->i_max = 16383;

    for (uint8_t i = 0; i < 64; i++) {
        data->f_min[i] = 0;
        data->f_max[i] = 16383;
    }

    for (uint8_t j = 0; j < 4; j++) {
        data->cv_scale[j].b = 0;
        data->cv_scale[j].m = 1;
    }
};

bool cv_cal_get_mv(const scale_t* cal, int16_t* mv1v, int16_t* mv3v) {
    if (cal->m == 0 || (cal->m == 1 && cal->b == 0)) return false;

    // the inverse of the calculations in op_CV_CAL_set, m and b are Q15
    double mv3 = 4915.0 * 32768.0 / 1.6383 / cal->m - cal->b / 32768.0 / 1.6383;
    double diff = (4915.0 - 1638.0) * 32768.0 / 1.6383 / cal->m;
    *mv3v = (int16_t)(mv3 + 0.5);
    *mv1v = (int16_t)(mv3 - diff + 0.5);
    return true;
}
