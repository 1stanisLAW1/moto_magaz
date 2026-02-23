#include "filtr_class.h"

#include<QString>
#include<QVector>
filtr_class::filtr_class() {}

QVector<QVector<QString> > filtr_class::filtr(QVector<QVector<QString> > list, QString min,QString max)
{
    QVector<QVector<QString>> list_filter;

    bool hasMin = !min.isEmpty();
    bool hasMax = !max.isEmpty();

    if (!hasMin && !hasMax) {
        return list;
    }

    double minValue = 0, maxValue = 0;
    bool minOk = false, maxOk = false;

    if (hasMin) {
        minValue = min.toDouble(&minOk);
        if (!minOk) minValue = 0;
    }

    if (hasMax) {
        maxValue = max.toDouble(&maxOk);
        if (!maxOk) maxValue = std::numeric_limits<double>::max();
    }

    for (const QVector<QString>& item : list) {

        int priceColumnIndex = 2;

        if (item.size() > priceColumnIndex) {
            QString priceStr = item[priceColumnIndex];
            bool priceOk = false;
            double price = priceStr.toDouble(&priceOk);

            if (!priceOk) {
                continue;
            }

            bool passesFilter = true;

            if (hasMin && minOk) {
                if (price < minValue) {
                    passesFilter = false;
                }
            }

            if (hasMax && maxOk) {
                if (price > maxValue) {
                    passesFilter = false;
                }
            }

            if (passesFilter) {
                list_filter.append(item);
            }
        }
    }

    return list_filter;
}
