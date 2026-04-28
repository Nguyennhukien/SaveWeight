#include "include/controller/ControllerCommon.h"

ControllerCommon::ControllerCommon()
{

}

QString ControllerCommon::generate(const point *array, int count) {
    QString result;
    for (int i = 0; i < count; ++i) {
        if(i < count-1) {
            result += QString::number(array[i].current)+"_";
        } else {
            result += QString::number(array[i].current);
        }
        //qInfo() << "generate: " << "- count: " << count << "-" << result;
    }
    return result;
}

bool ControllerCommon::increamentMember(point *array, int count) {
    //qInfo() << "increamentMember: " << &array[0] << "-" << array[0].current;
    bool result = false;
    int totalCurrent = 0, totalMax = 0;
    for (int i = 0; i < count; ++i) {
        totalCurrent += array[i].current;
        totalMax += array[i].end;
    }
    //qInfo() << "increamentMember 4: " << totalCurrent << "-" << totalMax << "-" << count;
    if(totalMax == totalCurrent) {
        result = false;
        return result;
    } else {
        result = true;
    }

    if(count == 1) {
        ++array[0].current;
    } else if(count > 1) {
        for (int i = count-1; i > 0; --i) {         // [a][b][c]: [c] is index max, but value is min
            //qInfo() << "increamentMember 0: " << array[i].current << "-" << array[i-1].current;
            if(array[i].current == array[i].end && array[i-1].current == array[i-1].end) {
                array[i].current = array[i].begin;
                //qInfo() << "increamentMember 1: " << array[i].current << "-" << array[i-1].current;
            } else if(array[i].current == array[i].end) {
                array[i].current = array[i].begin;
                ++array[i-1].current;
                //qInfo() << "increamentMember 2: " << array[i].current << "-" << array[i-1].current;
                break;
            } else {    //if(array[i].current < array[i].stop)
                ++array[i].current;
                //qInfo() << "increamentMember 3: " << array[i].current << "-" << array[i-1].current;
                break;
            }
        }
    } else {
        qInfo() << "Error count: " << count;
    }
    return result;
}
