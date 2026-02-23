#include "for_employees.h"
#include "filtr_class.h"
#include "info_class.h"
#include "qboxlayout.h"
#include "qlabel.h"
#include "qlineedit.h"
#include "qmessagebox.h"
#include "qpushbutton.h"
#include "qtabwidget.h"
#include "set_style_for_widget.h"
#include "ui_for_employees.h"
#include "work_db.h"

#include <QScrollArea>
#include <QPainter>


for_employees::for_employees(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::for_employees)
{
    ui->setupUi(this);

    QVBoxLayout* layout_main = new QVBoxLayout();

    kassa_container = nullptr;

    catalog_widget = catalog_main();
    kassa_widget = kassa_widg();
    korzina_widget =  update_korzina_widget();
    sklad_widget =  sklad_widget_();

    main_tabwidget = new QTabWidget();
    main_tabwidget->setTabPosition(QTabWidget::North);
    main_tabwidget->addTab(catalog_widget,"Каталог");
    main_tabwidget->addTab(korzina_widget,"Корзина");
    main_tabwidget->addTab(kassa_widget,"Касса");
    main_tabwidget->addTab(sklad_widget,"Контакты");

    layout_main->addWidget(main_tabwidget);

    main_tabwidget->setStyleSheet("QTabWidget::pane {"
    "   border: 1px solid darkgray;"
    "   background-color: #D3D3D3;"
    "   border-radius: 5px;"
    "   margin-top: -1px;"
    "}"

    "QTabBar::tab {"
    "   background-color: #A9A9A9;"
    "   color: #2F4F4F;"
    "   padding: 8px 20px;"
    "   margin-right: 2px;"
    "   border: 1px solid darkgray;"
    "   border-bottom: none;"
    "   border-top-left-radius: 4px;"
    "   border-top-right-radius: 4px;"
    "}"

    "QTabBar::tab:selected {"
    "   background-color: #C0C0C0;"
    "   color: #000000;"
    "   font-weight: bold;"
    "   border-bottom: 2px solid #4682B4;"
    "}"

    "QTabBar::tab:hover:!selected {"
    "   background-color: #B0B0B0;"
    "   color: #000000;"
    "}");

    this->setLayout(layout_main);

    set_style_for_widget* ssfw = new set_style_for_widget();
    ssfw->style_layout(layout_main);
}

for_employees::~for_employees()
{
    delete ui;
}

void for_employees::catalog(QString type)
{
    QWidget* parent_widget = qobject_cast<QWidget*>(catalog_widget->parent());
    QLayout* parent_layout = parent_widget ? parent_widget->layout() : nullptr;

    QWidget* new_catalog_widget = new QWidget();

    QPushButton* btn_back = new QPushButton("Назад");
    btn_back->setMaximumSize(100,30);

    connect(this, &for_employees::goBack, this, [=, this](){
        if(btn_back) {
            btn_back->click();
        }
    });

    connect(btn_back, &QPushButton::clicked, this, [=](){

        QWidget* main_widget = catalog_main();

        if(parent_layout) {
            int index = parent_layout->indexOf(new_catalog_widget);
            if(index >= 0) {
                parent_layout->replaceWidget(new_catalog_widget, main_widget);
                new_catalog_widget->deleteLater();
                catalog_widget = main_widget;
            }
        } else {
            if(parent_widget) {
                main_widget->setParent(parent_widget);
                new_catalog_widget->hide();
                main_widget->show();
                catalog_widget = main_widget;
            }
        }
    });

        QWidget* main_widget = catalog_set(type);
        QVBoxLayout* layout_main = new QVBoxLayout(new_catalog_widget);
        layout_main->addWidget(main_widget);
        layout_main->addWidget(btn_back);

        if(parent_layout) {
            int index = parent_layout->indexOf(catalog_widget);
            if(index >= 0) {
                parent_layout->replaceWidget(catalog_widget, new_catalog_widget);
                catalog_widget->deleteLater();
                catalog_widget = new_catalog_widget;
            }
        }

    return;
}

QWidget *for_employees::catalog_main()
{
    QWidget* main_widget = new QWidget();

    QVBoxLayout* main_layout = new QVBoxLayout(main_widget);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->setSpacing(0);

    QScrollArea* scroll_area = new QScrollArea();
    scroll_area->setWidgetResizable(true);
    scroll_area->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* content_widget = new QWidget();

    QGridLayout* grid_layout = new QGridLayout(content_widget);
    grid_layout->setSpacing(15);
    grid_layout->setContentsMargins(15, 15, 15, 15);

    int row = 0;
    int col = 0;
    const int WIDGETS_PER_ROW = 4;

    for(int i = 0; i < vector_catalog.size(); i++) {
        QWidget* item_widget = new QWidget();
        item_widget->setMinimumSize(200, 250);
        item_widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        set_style_for_widget* ssfw = new set_style_for_widget();
        ssfw->style_wid(item_widget);

        QVBoxLayout* item_layout = new QVBoxLayout(item_widget);
        item_layout->setSpacing(5);
        item_layout->setContentsMargins(10, 10, 10, 10);

        QVector<QString> ve = vector_catalog.at(i);

        if(ve.size() > 0) {
            QLabel* lbl = new QLabel(ve.at(0));
            lbl->setAlignment(Qt::AlignCenter);
            lbl->setStyleSheet("font-weight: bold; font-size: 14px;");
            item_layout->addWidget(lbl);
        }

        for(int a = 1; a < ve.size(); a++) {
            QPushButton* btn = new QPushButton(ve.at(a));
            btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
            btn->setMinimumHeight(30);
            item_layout->addWidget(btn);

            connect(btn,&QPushButton::clicked,this,[=]{
                categori_current = ve.at(0);
                catalog(btn->text());
                type_ = btn->text();
            });
        }

        item_layout->addStretch();

        grid_layout->addWidget(item_widget, row, col);

        col++;
        if(col >= WIDGETS_PER_ROW) {
            col = 0;
            row++;
        }
    }

    for(int c = 0; c < WIDGETS_PER_ROW; c++) {
        grid_layout->setColumnStretch(c, 1);
    }

    content_widget->setMinimumWidth(950);

    scroll_area->setWidget(content_widget);

    main_layout->addWidget(scroll_area);

    return main_widget;
}

void for_employees::clear_widget(QWidget * widget)
{
    if(QLayout* layout = widget->layout()) {
        clearLayout(layout);
        delete layout;
        widget->setLayout(nullptr);
    }

    // Удаляем все дочерние виджеты
    QList<QWidget*> children = widget->findChildren<QWidget*>("", Qt::FindDirectChildrenOnly);
    foreach(QWidget* child, children) {
        child->deleteLater();
    }

    // Обновляем виджет
    widget->update();
}

void for_employees::clearLayout(QLayout *layout)
{
    if(!layout) return;

    QLayoutItem* item;
    while((item = layout->takeAt(0)) != nullptr) {
        if(item->layout()) {
            clearLayout(item->layout());
            delete item->layout();
        }
        if(item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
}

QWidget *for_employees::catalog_set(QString type)
{
    work_db* wdb = new work_db();
    QVector<QVector<QString>> vector = wdb->get_list_catalog(type);
    
    QWidget* main_main = new QWidget();
    QWidget* up_widget = new QWidget();
    QVBoxLayout* layout_m = new QVBoxLayout();
    
    QLabel* lbl_min = new QLabel("мин.");
    QLabel* lbl_max = new QLabel("макс.");
    QLineEdit* min_price = new QLineEdit();
    min_price->setMaximumSize(300,30);
    min_price->setMinimumSize(300,30);

    QLineEdit* max_price = new QLineEdit();
    max_price->setMaximumSize(300,30);
    max_price->setMinimumSize(300,30);

    QPushButton* btn_filter = new QPushButton("Применить");
    btn_filter->setMaximumSize(100,30);
    btn_filter->setMinimumSize(100,30);
    btn_filter->setStyleSheet("font-size: 14px;");

    connect(btn_filter,&QPushButton::clicked,this,[=]{
        if(min_price->text()!=""||max_price->text()!=""){
            filtr_class* fc = new filtr_class();
            vector_filter_list = fc->filtr(vector,min_price->text(),max_price->text());
            QDialog* dialog_filter = new QDialog();
            QVBoxLayout *layout = new QVBoxLayout(this);
            QWidget* main_dialog = catalog_set_filter();
            layout->addWidget(main_dialog);
            dialog_filter->setLayout(layout);

            QString executablePath = QCoreApplication::applicationDirPath();
            QString filePath = executablePath + "/../resourses/ic.ico";
            QIcon icon(filePath);

            dialog_filter->setWindowTitle("Мото-сити");
            dialog_filter->resize(1500,900);
            dialog_filter->setWindowIcon(icon);
            dialog_filter->exec();
        }else{
        }
    });

    QHBoxLayout* h_layout_filter = new QHBoxLayout();

    h_layout_filter->addWidget(lbl_min);
    h_layout_filter->addWidget(min_price);
    h_layout_filter->addWidget(lbl_max);
    h_layout_filter->addWidget(max_price);
    h_layout_filter->addWidget(btn_filter);
    up_widget->setLayout(h_layout_filter);

    lbl_max->setStyleSheet("font-weight: bold; font-size: 14px;");
    lbl_min->setStyleSheet("font-weight: bold; font-size: 14px;");

    QWidget* main_widget = new QWidget();

    QVBoxLayout* main_layout = new QVBoxLayout(main_widget);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->setSpacing(0);

    QScrollArea* scroll_area = new QScrollArea();
    scroll_area->setWidgetResizable(true);
    scroll_area->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* content_widget = new QWidget();

    QGridLayout* grid_layout = new QGridLayout(content_widget);
    grid_layout->setSpacing(15);
    grid_layout->setContentsMargins(15, 15, 15, 15);

    int row = 0;
    int col = 0;
    const int WIDGETS_PER_ROW = 4;

    for(int i = 0; i < vector.size(); i++) {
        QWidget* item_widget = new QWidget();
        item_widget->setMinimumSize(350, 400);
        item_widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        item_widget->setStyleSheet(
            "QWidget {"
            "   border: 1px solid #ccc;"
            "   border-radius: 5px;"
            "   background-color: white;"
            "}"
            );

        QVBoxLayout* item_layout = new QVBoxLayout(item_widget);
        item_layout->setSpacing(5);
        item_layout->setContentsMargins(10, 10, 10, 10);

        QVector<QString> ve = vector.at(i);

        QString executablePath = QCoreApplication::applicationDirPath();
        QString itemName = ve.at(0);

        QStringList possibleExtensions = {".png", ".jpg", ".jpeg"};
        QPixmap productPixmap;
        bool imageLoaded = false;

        foreach(const QString& ext, possibleExtensions) {
            QString filePath = executablePath + QString("/../resourses/tovar/%1%2").arg(itemName).arg(ext);
            if(QFile::exists(filePath)) {
                productPixmap.load(filePath);
                if(!productPixmap.isNull()) {
                    imageLoaded = true;
                    break;
                }
            }
        }

        if(!imageLoaded) {
            QString filePath = executablePath + "/../resourses/tovar/motoscreen.jpg";
            productPixmap.load(filePath);
            productPixmap = productPixmap.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        } else {

            productPixmap = productPixmap.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }

        QLabel* imageLabel = new QLabel();
        imageLabel->setPixmap(productPixmap);
        imageLabel->setAlignment(Qt::AlignCenter);
        imageLabel->setStyleSheet("margin-bottom: 5px;");
        imageLabel->setFixedHeight(125);
        item_layout->addWidget(imageLabel);


        QStringList widgetData;
        for(int a = 0; a < ve.size(); a++) {
            QLabel* lbl = new QLabel();
            if(a == 2){
                lbl->setText(li.at(a)+ve.at(a)+" р");
            }else{
                lbl->setText(li.at(a)+ve.at(a));
            }
            lbl->setAlignment(Qt::AlignCenter);
            lbl->setStyleSheet("font-weight: bold; font-size: 14px;");
            item_layout->addWidget(lbl);

            widgetData.append(ve.at(a));
        }


        QPushButton* btn_like = create_btn(widgetData);
        item_layout->addWidget(btn_like);


        QPushButton* btn_info = new QPushButton("Информация");
        btn_info->setStyleSheet("font-weight: bold; font-size: 14px;");
        item_layout->addWidget(btn_info);

        connect(btn_info,&QPushButton::clicked,this,[=](){
            if(categori_current == "Экипировка" || categori_current == "Гусеничные комплекты "){
               info_class* ic = new info_class();
                ic->open_dialog_1(ve.at(0));
            }else{
                wdb->open_info(ve.at(0));
            }
        });

        item_layout->addStretch();

        grid_layout->addWidget(item_widget, row, col);

        col++;
        if(col >= WIDGETS_PER_ROW) {
            col = 0;
            row++;
        }

        set_style_for_widget* ssfw = new set_style_for_widget();
        ssfw->style_wid(item_widget);
    }


    for(int c = 0; c < WIDGETS_PER_ROW; c++) {
        grid_layout->setColumnStretch(c, 1);
    }

    content_widget->setMinimumWidth(1400);

    scroll_area->setWidget(content_widget);

    main_layout->addWidget(scroll_area);
    
    layout_m->addWidget(up_widget);
    layout_m->addWidget(main_widget);
    
    main_main->setLayout(layout_m);
        
    return main_main;
}

QPushButton *for_employees::create_btn(const QStringList &widgetData)
{
    QPixmap pixmap;

    bool btn_check_ = false;

    QString imagePath = QCoreApplication::applicationDirPath() + "/../resourses/heart_white.png";
    pixmap.load(imagePath);

    QPushButton* imageButton = new QPushButton();
    int buttonSize = 70;
    imageButton->setMinimumSize(buttonSize, buttonSize);
    imageButton->setMaximumSize(buttonSize, buttonSize);

    imageButton->setIcon(QIcon(pixmap.scaled(buttonSize, buttonSize, Qt::KeepAspectRatio, Qt::SmoothTransformation)));

    connect(imageButton, &QPushButton::clicked, this, [buttonSize, imageButton, widgetData, btn_check_, this]() mutable {
        btn_check_ = !btn_check_;

        QString path = QCoreApplication::applicationDirPath() +
                       QString("/../../../resourses/heart_%1.png")
                           .arg(btn_check_ ? "red" : "white");

        QPixmap pix(path);
        if(!pix.isNull()) {
            imageButton->setIcon(QIcon(pix.scaled(buttonSize, buttonSize, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
        }

        if(btn_check_ == true){
            QList<QString>list;
            for(int i = 0; i < widgetData.size(); i++) {
                list.append(widgetData.at(i));
            }
            korzina_list.append(list);
        }else{
            QList<QString>list;
            for(int i = 0; i < widgetData.size(); i++) {
                list.append(widgetData.at(i));
            }

            for(int a = 0; a<korzina_list.size(); a++){
                if(korzina_list.at(a) == list){
                    korzina_list.removeAt(a);
                    break;
                }
            }
        }

        update_korzina_content();
    });

    return imageButton;
}

QWidget *for_employees::update_korzina_widget()
{
    if (korzina_widget) {
        update_korzina_content();
        return korzina_widget;
    }

    QWidget* main_widget = new QWidget();

    QVBoxLayout* main_layout = new QVBoxLayout(main_widget);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->setSpacing(0);

    QScrollArea* scroll_area = new QScrollArea();
    scroll_area->setWidgetResizable(true);
    scroll_area->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* content_widget = create_korzina_content_widget();
    scroll_area->setWidget(content_widget);

    main_layout->addWidget(scroll_area);

    korzina_widget = main_widget;
    return main_widget;
}

QWidget *for_employees::create_korzina_content_widget()
{
    QWidget* content_widget = new QWidget();

    QVBoxLayout* main_layout = new QVBoxLayout(content_widget);

    QHBoxLayout* lay = new QHBoxLayout();

    int total_price = 0;
    for(int i = 0; i < korzina_list.size(); i++) {
        QVector<QString> ve = korzina_list.at(i);
        if(ve.size() > 2) {
            QString price_str = ve.at(2);
            price_str = price_str.trimmed();
            bool ok;
            int price = price_str.toInt(&ok);
            if(ok) {
                total_price += price;
            }
        }
    }

    lbl_price = new QLabel(QString::number(total_price) +" ₽");
    QPushButton *lbl = new QPushButton("К оформлению: ");
    lay->addWidget(lbl);
    lay->addWidget(lbl_price);

    QGridLayout* grid_layout = new QGridLayout();
    grid_layout->setSpacing(15);
    grid_layout->setContentsMargins(15, 15, 15, 15);

    int row = 0;
    int col = 0;
    const int WIDGETS_PER_ROW = 4;

    for(int i = 0; i < korzina_list.size(); i++) {
        QWidget* item_widget = new QWidget();
        item_widget->setMinimumSize(350, 400);
        item_widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        item_widget->setStyleSheet(
            "QWidget {"
            "   border: 1px solid #ccc;"
            "   border-radius: 5px;"
            "   background-color: white;"
            "}"
            );


        QHBoxLayout* layout = new QHBoxLayout();
        QLabel* lbl = new QLabel("1");
        lbl->setAlignment(Qt::AlignCenter);
        QPushButton* btn_minus = new QPushButton("-");
        QPushButton* btn_plus = new QPushButton("+");
        layout->addWidget(btn_minus);
        layout->addWidget(lbl);
        layout->addWidget(btn_plus);


        QVBoxLayout* item_layout = new QVBoxLayout(item_widget);
        item_layout->setSpacing(5);
        item_layout->setContentsMargins(10, 10, 10, 10);

        QVector<QString> ve = korzina_list.at(i);

        int unit_price = ve.at(2).toInt();

        connect(btn_minus, &QPushButton::clicked, this, [=](){
            int currentValue = lbl->text().toInt();
            if(currentValue > 1) {
                currentValue--;
                lbl->setText(QString::number(currentValue));

                int current_price = lbl_price->text().replace(" ₽", "").toInt();
                int new_price = current_price - unit_price;
                lbl_price->setText(QString::number(new_price) + " ₽");
            }
        });

        connect(btn_plus, &QPushButton::clicked, this, [=](){
            int currentValue = lbl->text().toInt();
            if(currentValue < ve.at(1).toInt()) {
                currentValue++;
                lbl->setText(QString::number(currentValue));

                int current_price = lbl_price->text().replace(" ₽", "").toInt();
                int new_price = current_price + unit_price;
                lbl_price->setText(QString::number(new_price) + " ₽");
            }
        });



        QString executablePath = QCoreApplication::applicationDirPath();
        QString itemName = ve.at(0);

        QStringList possibleExtensions = {".png", ".jpg", ".jpeg"};
        QPixmap productPixmap;

        foreach(const QString& ext, possibleExtensions) {
            QString filePath = executablePath + QString("/../resourses/tovar/%1%2").arg(itemName).arg(ext);
            if(QFile::exists(filePath)) {
                productPixmap.load(filePath);
            }
        }

        productPixmap = productPixmap.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);

        QLabel* imageLabel = new QLabel();
        imageLabel->setPixmap(productPixmap);
        imageLabel->setAlignment(Qt::AlignCenter);
        imageLabel->setStyleSheet("margin-bottom: 5px;");
        imageLabel->setFixedHeight(125);
        item_layout->addWidget(imageLabel);

        QStringList widgetData;
        for(int a = 0; a < ve.size(); a++) {
            QLabel* lbl = new QLabel();
            if(a == 2){
                lbl->setText(li.at(a)+ve.at(a)+" р");
            }else{
                lbl->setText(li.at(a)+ve.at(a));
            }
            lbl->setAlignment(Qt::AlignCenter);
            lbl->setStyleSheet("font-weight: bold; font-size: 14px;");
            item_layout->addWidget(lbl);

            widgetData.append(ve.at(a));
        }
        item_layout->addLayout(layout);

        item_layout->addStretch();

        grid_layout->addWidget(item_widget, row, col);

        col++;
        if(col >= WIDGETS_PER_ROW) {
            col = 0;
            row++;
        }

        set_style_for_widget* ssfw = new set_style_for_widget();
        ssfw->style_wid(item_widget);
    }

    for(int c = 0; c < WIDGETS_PER_ROW; c++) {
        grid_layout->setColumnStretch(c, 1);
    }

    connect(lbl,&QPushButton::clicked,this,[=](){
        QList<QList<QString>> lis;

        for(int i = 0; i < korzina_list.size(); i++) {
            QVector<QString> originalItem = korzina_list.at(i);

            int row = i / WIDGETS_PER_ROW;
            int col = i % WIDGETS_PER_ROW;

            QWidget* itemWidget = qobject_cast<QWidget*>(grid_layout->itemAtPosition(row, col)->widget());
            if(itemWidget) {
                QVBoxLayout* itemLayout = qobject_cast<QVBoxLayout*>(itemWidget->layout());
                if(itemLayout) {
                    QLabel* quantityLabel = nullptr;

                    for(int j = 0; j < itemLayout->count(); j++) {
                        QLayoutItem* layoutItem = itemLayout->itemAt(j);
                        if(layoutItem && layoutItem->layout()) {
                            QLayout* innerLayout = layoutItem->layout();
                            for(int k = 0; k < innerLayout->count(); k++) {
                                QLayoutItem* innerItem = innerLayout->itemAt(k);
                                if(innerItem && innerItem->widget()) {
                                    QLabel* label = qobject_cast<QLabel*>(innerItem->widget());
                                    if(label && label->text().toInt() > 0) {
                                        quantityLabel = label;
                                        break;
                                    }
                                }
                            }
                            if(quantityLabel) break;
                        }
                    }

                    if(quantityLabel) {
                        int quantity = quantityLabel->text().toInt();

                        QList<QString> modifiedItem = originalItem.toList();

                        if(modifiedItem.size() > 1) {
                            modifiedItem[1] = QString::number(1);
                        }

                        for(int j = 0; j < quantity; j++) {
                            lis.append(modifiedItem);
                        }
                    }
                }
            }
        }

        work_db* wdb = new work_db();
        wdb->history_buy(lis);
        wdb->edit_table_catalog(lis);
        info_message("Ваш заказ на сумму "+lbl_price->text() + " успешно оплачен");

        lis.clear();
        korzina_list.clear();
        clearLayout(grid_layout);
        lbl_price->setText("0 ₽");
        emit goBack();
        main_tabwidget->setCurrentIndex(0);
    });

    main_layout->addLayout(lay);

    main_layout->addLayout(grid_layout);

    main_layout->addStretch();

    content_widget->setMinimumWidth(1400);

    return content_widget;
}

void for_employees::update_korzina_content()
{
    if (!korzina_widget) return;

    QScrollArea* scroll_area = korzina_widget->findChild<QScrollArea*>();
    if (!scroll_area) return;

    QWidget* old_content = scroll_area->widget();
    if (!old_content) return;

    QWidget* new_content = create_korzina_content_widget();

    scroll_area->takeWidget();
    if (old_content) {
        old_content->deleteLater();
    }
    scroll_area->setWidget(new_content);
}

void for_employees::info_message(QString str)
{
    QMessageBox* errorMessageBox  = new QMessageBox();
    errorMessageBox ->setWindowTitle("Информация!");
    errorMessageBox ->setText(str);
    errorMessageBox->show();
}

QWidget* for_employees::sklad_widget_()
{
    QWidget* main_widget = new QWidget();

    QScrollArea* scroll_area = new QScrollArea(main_widget);
    scroll_area->setWidgetResizable(true);
    scroll_area->setFrameShape(QFrame::NoFrame);
    scroll_area->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll_area->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* content_widget = new QWidget();
    QVBoxLayout* content_layout = new QVBoxLayout(content_widget);
    content_layout->setContentsMargins(10, 10, 10, 10);
    content_layout->setSpacing(15);

    work_db wd;
    QVector<QVector<QString>> address_data = wd.get_list_adress();

    for (const QVector<QString>& place_data : address_data) {

        QFrame* frame = new QFrame();
        frame->setFrameStyle(QFrame::Box);
        frame->setLineWidth(1);
        frame->setStyleSheet(
            "QFrame { "
            "background-color: white; "
            "border-radius: 8px; "
            "border: 1px solid #e0e0e0; "
            "}"
            );

        QVBoxLayout* frame_layout = new QVBoxLayout(frame);
        frame_layout->setContentsMargins(20, 15, 20, 15);
        frame_layout->setSpacing(8);

        QLabel* title_label = new QLabel("НАЗВАНИЕ И АДРЕС");
        title_label->setAlignment(Qt::AlignCenter);
        title_label->setStyleSheet(
            "QLabel { "
            "font-size: 16px; "
            "font-weight: bold; "
            "color: #333333; "
            "padding-bottom: 5px; "
            "}"
            );
        frame_layout->addWidget(title_label);

        QFrame* line = new QFrame();
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        line->setStyleSheet("background-color: #cccccc;");
        line->setFixedHeight(2);
        frame_layout->addWidget(line);

        QLabel* name_label = new QLabel(place_data[0]);
        name_label->setStyleSheet(
            "QLabel { "
            "font-size: 14px; "
            "font-weight: bold; "
            "color: #2c3e50; "
            "margin-top: 10px; "
            "}"
            );
        name_label->setWordWrap(true);
        frame_layout->addWidget(name_label);

        QLabel* type_label = new QLabel(place_data[1]);
        type_label->setStyleSheet(
            "QLabel { "
            "font-size: 12px; "
            "color: #7f8c8d; "
            "font-style: italic; "
            "margin: 5px 0; "
            "}"
            );
        type_label->setWordWrap(true);
        frame_layout->addWidget(type_label);

        QLabel* phone_label = new QLabel("📞 " + place_data[2]);
        phone_label->setStyleSheet(
            "QLabel { "
            "font-size: 13px; "
            "color: #2980b9; "
            "margin: 5px 0; "
            "}"
            );
        frame_layout->addWidget(phone_label);

        QLabel* hours_label = new QLabel("🕐 " + place_data[3]);
        hours_label->setStyleSheet(
            "QLabel { "
            "font-size: 12px; "
            "color: #27ae60; "
            "margin: 5px 0; "
            "}"
            );
        hours_label->setWordWrap(true);
        frame_layout->addWidget(hours_label);

        content_layout->addWidget(frame);

        set_style_for_widget* ssfw = new set_style_for_widget();
        ssfw->style_layout(frame_layout);
    }

    content_layout->addStretch();

    scroll_area->setWidget(content_widget);

    QVBoxLayout* main_layout = new QVBoxLayout(main_widget);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->addWidget(scroll_area);

    return main_widget;
}

QWidget *for_employees::catalog_set_filter()
{
    QWidget* main_widget = new QWidget();

    QVBoxLayout* main_layout = new QVBoxLayout(main_widget);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->setSpacing(0);

    QScrollArea* scroll_area = new QScrollArea();
    scroll_area->setWidgetResizable(true);
    scroll_area->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);

    QWidget* content_widget = new QWidget();

    QGridLayout* grid_layout = new QGridLayout(content_widget);
    grid_layout->setSpacing(15);
    grid_layout->setContentsMargins(15, 15, 15, 15);

    int row = 0;
    int col = 0;
    const int WIDGETS_PER_ROW = 4;

    for(int i = 0; i < vector_filter_list.size(); i++) {
        QWidget* item_widget = new QWidget();
        item_widget->setMinimumSize(350, 400);
        item_widget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        item_widget->setStyleSheet(
            "QWidget {"
            "   border: 1px solid #ccc;"
            "   border-radius: 5px;"
            "   background-color: white;"
            "}"
            );

        QVBoxLayout* item_layout = new QVBoxLayout(item_widget);
        item_layout->setSpacing(5);
        item_layout->setContentsMargins(10, 10, 10, 10);

        QVector<QString> ve = vector_filter_list.at(i);

        QString executablePath = QCoreApplication::applicationDirPath();
        QString itemName = ve.at(0);

        QStringList possibleExtensions = {".png", ".jpg", ".jpeg"};
        QPixmap productPixmap;
        bool imageLoaded = false;

        foreach(const QString& ext, possibleExtensions) {
            QString filePath = executablePath + QString("/../../../resourses/tovar/%1%2").arg(itemName).arg(ext);
            if(QFile::exists(filePath)) {
                productPixmap.load(filePath);
                if(!productPixmap.isNull()) {
                    imageLoaded = true;
                    break;
                }
            }
        }

        if(!imageLoaded) {
            productPixmap = QPixmap(120, 120);
            productPixmap.fill(QColor(240, 240, 240));
            QPainter painter(&productPixmap);
            painter.setPen(Qt::gray);
            painter.drawText(productPixmap.rect(), Qt::AlignCenter, "Нет\nизобр.");
        } else {

            productPixmap = productPixmap.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }

        QLabel* imageLabel = new QLabel();
        imageLabel->setPixmap(productPixmap);
        imageLabel->setAlignment(Qt::AlignCenter);
        imageLabel->setStyleSheet("margin-bottom: 5px;");
        imageLabel->setFixedHeight(125);
        item_layout->addWidget(imageLabel);


        QStringList widgetData;
        for(int a = 0; a < ve.size(); a++) {
            QLabel* lbl = new QLabel();
            if(a == 2){
                lbl->setText(li.at(a)+ve.at(a)+" р");
            }else{
                lbl->setText(li.at(a)+ve.at(a));
            }
            lbl->setAlignment(Qt::AlignCenter);
            lbl->setStyleSheet("font-weight: bold; font-size: 14px;");
            item_layout->addWidget(lbl);

            widgetData.append(ve.at(a));
        }


        QPushButton* btn_like = create_btn(widgetData);
        item_layout->addWidget(btn_like);

        item_layout->addStretch();

        grid_layout->addWidget(item_widget, row, col);

        col++;
        if(col >= WIDGETS_PER_ROW) {
            col = 0;
            row++;
        }
    }

    for(int c = 0; c < WIDGETS_PER_ROW; c++) {
        grid_layout->setColumnStretch(c, 1);
    }

    content_widget->setMinimumWidth(1400);

    scroll_area->setWidget(content_widget);

    main_layout->addWidget(scroll_area);
    vector_filter_list.clear();

    return main_widget;
}

QWidget *for_employees::kassa_widg()
{
    work_db* db = new work_db();
    QList<QList<QString>> data = db->get_list_kassa();

    std::sort(data.begin(), data.end(), [](const QList<QString>& a, const QList<QString>& b) {
        if (a.size() >= 4 && b.size() >= 4) {
            return QDate::fromString(a.at(3), "yyyy-MM-dd") >
                   QDate::fromString(b.at(3), "yyyy-MM-dd");
        }
        return false;
    });

    QWidget* main_widget = new QWidget();

    mainLayout = new QVBoxLayout(main_widget);
    mainLayout->setSpacing(15);

    QPushButton* refreshButton = new QPushButton("🔄 Обновить");
    refreshButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #4CAF50;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 4px;"
        "  padding: 8px 16px;"
        "  font-weight: bold;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #45a049;"
        "}"
        "QPushButton:pressed {"
        "  background-color: #3d8b40;"
        "}"
        );
    refreshButton->setCursor(Qt::PointingHandCursor);

    connect(refreshButton, &QPushButton::clicked, this, [this]() {
        updateKassaWidget();
        main_tabwidget->addTab(sklad_widget,"Контакты");
    });

    mainLayout->addWidget(refreshButton);

    QHBoxLayout* headerLayout = new QHBoxLayout();
    QLabel* iconLabel = new QLabel("📋");
    iconLabel->setStyleSheet("font-size: 20px;");
    QLabel* title = new QLabel("История покупок");
    title->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50;");

    headerLayout->addWidget(iconLabel);
    headerLayout->addWidget(title);
    headerLayout->addStretch();
    mainLayout->addLayout(headerLayout);

    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameShape(QFrame::NoFrame);

    QWidget* scrollContent = new QWidget();
    QVBoxLayout* cardsLayout = new QVBoxLayout(scrollContent);
    cardsLayout->setSpacing(10);

    for (const QList<QString>& record : data) {
        if (record.size() >= 4) {
            QFrame* card = new QFrame();
            card->setFrameStyle(QFrame::StyledPanel | QFrame::Raised);
            card->setStyleSheet(
                "QFrame {"
                "  background-color: white;"
                "  border-radius: 8px;"
                "  border: 1px solid #e0e0e0;"
                "  padding: 15px;"
                "}"
                "QLabel {"
                "  font-size: 13px;"
                "}"
                "QLabel#title {"
                "  font-size: 14px;"
                "  font-weight: bold;"
                "  color: #2c3e50;"
                "}"
                );

            QVBoxLayout* cardLayout = new QVBoxLayout(card);

            QLabel* nameLabel = new QLabel(record.at(0));
            nameLabel->setObjectName("title");
            nameLabel->setWordWrap(true);
            cardLayout->addWidget(nameLabel);

            QHBoxLayout* detailsLayout = new QHBoxLayout();

            detailsLayout->setContentsMargins(0, 20, 0, 0);

            QLabel* countLabel = new QLabel("Количество: " + record.at(1));
            QLabel* priceLabel = new QLabel("Цена: " + record.at(2) + " ₽");

            QDate date = QDate::fromString(record.at(3), "yyyy-MM-dd");
            QLabel* dateLabel = new QLabel("Дата: " + date.toString("dd.MM.yyyy"));

            detailsLayout->addWidget(countLabel);
            detailsLayout->addWidget(priceLabel);
            detailsLayout->addWidget(dateLabel);
            detailsLayout->addStretch();

            cardLayout->addLayout(detailsLayout);
            cardsLayout->addWidget(card);

            cardLayout->setContentsMargins(30, 30, 30, 30);

            set_style_for_widget* ssfw = new set_style_for_widget();
            ssfw->style_layout(cardLayout);
        }
    }

    cardsLayout->addStretch();
    scrollArea->setWidget(scrollContent);
    mainLayout->addWidget(scrollArea);

    if (!data.isEmpty()) {
        QFrame* statsFrame = new QFrame();
        statsFrame->setStyleSheet(
            "QFrame {"
            "  background-color: #f8f9fa;"
            "  border-radius: 6px;"
            "  padding: 10px;"
            "  border: 1px solid #dee2e6;"
            "}"
            );

        QHBoxLayout* statsLayout = new QHBoxLayout(statsFrame);
        QLabel* totalLabel = new QLabel(QString("Всего записей: %1").arg(data.size()));
        totalLabel->setStyleSheet("font-size: 13px; color: #6c757d;");
        statsLayout->addWidget(totalLabel);
        statsLayout->addStretch();

        mainLayout->addWidget(statsFrame);
    }

    return main_widget;
}

void for_employees::updateKassaWidget()
{
    if (!kassa_widget) {
        kassa_widget = kassa_widg();
        int tabIndex = findKassaTabIndex();
        if (tabIndex != -1) {
            main_tabwidget->widget(tabIndex)->deleteLater();
            main_tabwidget->insertTab(tabIndex, kassa_widget, "Касса");
            main_tabwidget->setCurrentIndex(tabIndex);
        }
        return;
    }

    int currentTabIndex = main_tabwidget->currentIndex();
    int kassaTabIndex = findKassaTabIndex();

    if (kassaTabIndex != -1) {
        QWidget* oldTabWidget = main_tabwidget->widget(kassaTabIndex);
        if (oldTabWidget) {
            oldTabWidget->setParent(nullptr);
            oldTabWidget->hide();
        }

        QWidget* newKassaWidget = kassa_widg();

        main_tabwidget->removeTab(kassaTabIndex);
        main_tabwidget->insertTab(kassaTabIndex, newKassaWidget, "Касса");

        if (kassa_widget) {
            kassa_widget->deleteLater();
        }

        kassa_widget = newKassaWidget;

        if (currentTabIndex >= main_tabwidget->count()) {
            currentTabIndex = main_tabwidget->count() - 1;
        }
        main_tabwidget->setCurrentIndex(currentTabIndex);
    }
}

int for_employees::findKassaTabIndex()
{
    for (int i = 0; i < main_tabwidget->count(); i++) {
        if (main_tabwidget->tabText(i) == "Касса") {
            return i;
        }
    }
    return -1;
}
