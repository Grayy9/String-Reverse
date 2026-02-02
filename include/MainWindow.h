#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QComboBox>
#include <QSpinBox>
#include <QVBoxLayout>
#include <QHBoxLayout>

#include "OGLWidget.h"
#include "GCodeLoader.h"
#include "WorkpieceCalculator.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onSelectFile();
    void onCalculate();
    void updateInfoLabel();

private:
    void setupOverlayControls();

    QLineEdit *m_filePathEdit;
    QPushButton *m_btnSelect;
    QPushButton *m_btnCalc;
    QPushButton *m_btnToggleVec;

    QComboBox *m_comboType;
    QDoubleSpinBox *m_spinSize;

    OGLWidget *m_oglWidget;
    QLabel *m_statusLabel;

    QLabel *m_overlayInfoLabel;
    QWidget *m_viewBtnContainer;
};

#endif // MAINWINDOW_H