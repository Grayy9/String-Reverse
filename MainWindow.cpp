#include "MainWindow.h"
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    setWindowTitle("G代码三维可视化系统");
    resize(1280, 800);

    // QSS 样式表
    QString qss = R"(
        QPushButton {
            font-size: 14px;
            padding: 8px 15px;
            font-weight: bold;
            border-radius: 4px;
            background-color: #0078D7;
            color: white;
        }
        QPushButton:hover { background-color: #1084E3; }
        QPushButton:pressed { background-color: #006CC1; }
        QPushButton:disabled { background-color: #CCCCCC; color: #666666; }
        QPushButton#VecToggle { background-color: #444; }
        QPushButton#VecToggle:checked { background-color: #D83B01; }
        
        QLabel { font-size: 14px; }
        QLineEdit { padding: 6px; font-size: 14px; }
        QComboBox { padding: 6px; font-size: 14px; }
        QDoubleSpinBox { padding: 6px; font-size: 14px; }
    )";
    this->setStyleSheet(qss);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // 顶部控制栏
    QHBoxLayout *topLayout = new QHBoxLayout();

    m_filePathEdit = new QLineEdit();
    m_filePathEdit->setPlaceholderText("请选择 Z3P 或 G代码文件...");
    m_filePathEdit->setReadOnly(true);
    m_btnSelect = new QPushButton("选择文件");

    m_comboType = new QComboBox();
    m_comboType->addItem("圆管 (Round)", 0);
    m_comboType->addItem("方管 (Square)", 1);

    m_spinSize = new QDoubleSpinBox();
    m_spinSize->setRange(10.0, 1000.0);
    m_spinSize->setValue(50.0);
    m_spinSize->setSuffix(" mm");
    m_spinSize->setPrefix("尺寸: ");

    m_btnCalc = new QPushButton("开始反算");
    m_btnCalc->setEnabled(false);

    m_btnToggleVec = new QPushButton("隐藏向量");
    m_btnToggleVec->setObjectName("VecToggle");
    m_btnToggleVec->setCheckable(true);
    m_btnToggleVec->setChecked(true);

    topLayout->addWidget(new QLabel("文件路径:"));
    topLayout->addWidget(m_filePathEdit, 1);
    topLayout->addWidget(m_btnSelect);
    topLayout->addSpacing(20);
    topLayout->addWidget(new QLabel("管材类型:"));
    topLayout->addWidget(m_comboType);
    topLayout->addWidget(m_spinSize);
    topLayout->addSpacing(20);
    topLayout->addWidget(m_btnCalc);
    topLayout->addWidget(m_btnToggleVec);

    m_oglWidget = new OGLWidget();
    m_oglWidget->setMinimumSize(800, 600);

    setupOverlayControls();

    m_statusLabel = new QLabel("就绪.");
    m_statusLabel->setStyleSheet("color: gray; font-size: 12px;");

    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(m_oglWidget, 1);
    mainLayout->addWidget(m_statusLabel);

    connect(m_btnSelect, &QPushButton::clicked, this, &MainWindow::onSelectFile);
    connect(m_btnCalc, &QPushButton::clicked, this, &MainWindow::onCalculate);

    connect(m_btnToggleVec, &QPushButton::toggled, [this](bool checked)
            {
        m_oglWidget->setVectorsVisible(checked);
        m_btnToggleVec->setText(checked ? "隐藏向量" : "显示向量"); });

    connect(m_spinSize, &QDoubleSpinBox::valueChanged, this, &MainWindow::updateInfoLabel);
    connect(m_oglWidget, &OGLWidget::zoomChanged, this, &MainWindow::updateInfoLabel);
}

MainWindow::~MainWindow() {}

void MainWindow::setupOverlayControls()
{
    m_viewBtnContainer = new QWidget(m_oglWidget);
    QVBoxLayout *vbox = new QVBoxLayout(m_viewBtnContainer);
    vbox->setSpacing(5);
    vbox->setContentsMargins(5, 5, 5, 5);

    auto createViewBtn = [&](const QString &text, OGLWidget::ViewAngle angle)
    {
        QPushButton *btn = new QPushButton(text);
        btn->setFixedSize(60, 30);
        btn->setStyleSheet("QPushButton { font-size: 12px; padding: 2px; background-color: rgba(255, 255, 255, 0.8); color: black; border: 1px solid #999; }"
                           "QPushButton:hover { background-color: white; }");
        connect(btn, &QPushButton::clicked, [this, angle]()
                { m_oglWidget->setViewAngle(angle); });
        vbox->addWidget(btn);
    };

    createViewBtn("主视图", OGLWidget::ViewFront);
    createViewBtn("后视图", OGLWidget::ViewBack);
    createViewBtn("左视图", OGLWidget::ViewLeft);
    createViewBtn("右视图", OGLWidget::ViewRight);
    createViewBtn("俯视图", OGLWidget::ViewTop);
    createViewBtn("仰视图", OGLWidget::ViewBottom);
    createViewBtn("等轴测", OGLWidget::ViewISO);

    m_overlayInfoLabel = new QLabel(m_oglWidget);
    m_overlayInfoLabel->setStyleSheet("QLabel { color: #00FF00; font-weight: bold; background-color: rgba(0, 0, 0, 0.5); padding: 5px; border-radius: 3px; }");
    updateInfoLabel();

    m_oglWidget->setOverlayWidgets(m_viewBtnContainer, m_overlayInfoLabel);
}

void MainWindow::updateInfoLabel()
{
    double size = m_spinSize->value();
    float zoom = m_oglWidget->getCurrentZoom();

    m_overlayInfoLabel->setText(QString("管材尺寸: %1 mm\n视口缩放 (Z): %2")
                                    .arg(size, 0, 'f', 1)
                                    .arg(zoom, 0, 'f', 1));
    m_overlayInfoLabel->adjustSize();
}

void MainWindow::onSelectFile()
{
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "打开 G代码文件", "", "G代码文件 (*.Z3P *.txt *.nc);;所有文件 (*)");

    if (!fileName.isEmpty())
    {
        m_filePathEdit->setText(fileName);
        m_btnCalc->setEnabled(true);
        m_statusLabel->setText("文件已加载。请设置参数并点击开始反算。");
    }
}

void MainWindow::onCalculate()
{
    QString file = m_filePathEdit->text();
    if (file.isEmpty())
        return;

    // 根据 currentIndex 获取正确的类型 (0代表圆管，1代表方管)
    int idx = m_comboType->currentIndex();
    TubeType type = (idx == 0) ? TubeType::Round : TubeType::Square;

    double size = m_spinSize->value();

    m_statusLabel->setText("正在解析...");
    QList<MachinePoint> rawData = GCodeLoader::loadFile(file);

    if (rawData.isEmpty())
    {
        m_statusLabel->setText("错误: 文件中未发现有效数据。");
        return;
    }

    m_oglWidget->setTubeSettings(type, size);

    m_statusLabel->setText("正在计算几何模型...");
    QList<WorkpiecePoint> modelData = WorkpieceCalculator::calculate(rawData, type, size);

    m_oglWidget->setData(modelData);

    m_statusLabel->setText(QString("计算完成。点数: %1。类型: %2。")
                               .arg(modelData.size())
                               .arg(type == TubeType::Round ? "圆管" : "方管"));
}