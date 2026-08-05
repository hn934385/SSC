#include "kline_widget.h"
#include <algorithm>
#include <cmath>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QComboBox>
#include <cfloat>  // ✅ 添加这个头文件
#include <climits> // ✅ 如果需要 INT_MAX 等

KLineWidget::KLineWidget(QWidget *parent)
    : QWidget(parent)
    , m_klineData(nullptr)
    , m_visibleCount(80)
    , m_startIndex(0)
    , m_minPrice(0)
    , m_maxPrice(0)
    , m_padding(0.08)
    , m_showMA(true)
    , m_maPeriod(5)
    , m_chartType(CANDLESTICK)
    , m_leftMargin(60)
    , m_rightMargin(20)
    , m_topMargin(20)
    , m_bottomMargin(20)
    , m_isDragging(false)
    , m_dragStartX(0)
    , m_dragStartIndex(0)
    , m_showCrosshair(false)
    , m_mouseX(0)
    , m_mouseY(0)
{
    setMinimumSize(800, 500);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(30, 30, 35));
    setPalette(pal);
    setAutoFillBackground(true);

    // 放大按钮
    m_btnZoomIn = new QPushButton("🔍+", this);
    m_btnZoomIn->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(50, 50, 60, 200);"
        "   color: white;"
        "   border: 1px solid #666;"
        "   border-radius: 4px;"
        "   padding: 5px 10px;"
        "   font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(100, 100, 120, 220);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(40, 40, 50, 240);"
        "}"
        );
    m_btnZoomIn->setToolTip("放大 K 线 (滚轮上滑)");
    connect(m_btnZoomIn, &QPushButton::clicked, this, &KLineWidget::onZoomInClicked);
    m_btnZoomIn->move(10, 10);
    m_btnZoomIn->resize(40, 30);
    m_btnZoomIn->show();

    // 缩小按钮
    m_btnZoomOut = new QPushButton("🔍-", this);
    m_btnZoomOut->setStyleSheet(m_btnZoomIn->styleSheet());
    m_btnZoomOut->setToolTip("缩小 K 线 (滚轮下滑)");
    connect(m_btnZoomOut, &QPushButton::clicked, this, &KLineWidget::onZoomOutClicked);
    m_btnZoomOut->move(55, 10);
    m_btnZoomOut->resize(40, 30);
    m_btnZoomOut->show();

    // 重置按钮
    m_btnResetView = new QPushButton("⟲", this);
    m_btnResetView->setStyleSheet(m_btnZoomIn->styleSheet());
    m_btnResetView->setToolTip("重置视图");
    connect(m_btnResetView, &QPushButton::clicked, this, &KLineWidget::onResetViewClicked);
    m_btnResetView->move(100, 10);
    m_btnResetView->resize(40, 30);
    m_btnResetView->show();

    // MA5 按钮
    m_btnMA5 = new QPushButton("MA5", this);
    m_btnMA5->setStyleSheet(
        "QPushButton {"
        "   background-color: rgba(255, 200, 50, 180);"
        "   color: black;"
        "   border: 1px solid #FFC832;"
        "   border-radius: 4px;"
        "   padding: 3px 8px;"
        "   font-size: 11px;"
        "   font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "   background-color: rgba(255, 200, 50, 220);"
        "}"
        "QPushButton:pressed {"
        "   background-color: rgba(200, 160, 30, 240);"
        "}"
        "QPushButton:checked {"
        "   background-color: rgba(255, 200, 50, 255);"
        "   border: 2px solid #FFC832;"
        "}"
        );
    m_btnMA5->setCheckable(true);
    m_btnMA5->setChecked(true);
    m_btnMA5->setToolTip("显示 MA5 均线");
    connect(m_btnMA5, &QPushButton::clicked, this, &KLineWidget::onMA5Clicked);
    m_btnMA5->move(150, 10);
    m_btnMA5->resize(45, 25);
    m_btnMA5->show();

    // MA10 按钮
    m_btnMA10 = new QPushButton("MA10", this);
    m_btnMA10->setStyleSheet(m_btnMA5->styleSheet());
    m_btnMA10->setCheckable(true);
    m_btnMA10->setChecked(false);
    m_btnMA10->setToolTip("显示 MA10 均线");
    connect(m_btnMA10, &QPushButton::clicked, this, &KLineWidget::onMA10Clicked);
    m_btnMA10->move(200, 10);
    m_btnMA10->resize(45, 25);
    m_btnMA10->show();

    // MA20 按钮
    m_btnMA20 = new QPushButton("MA20", this);
    m_btnMA20->setStyleSheet(m_btnMA5->styleSheet());
    m_btnMA20->setCheckable(true);
    m_btnMA20->setChecked(false);
    m_btnMA20->setToolTip("显示 MA20 均线");
    connect(m_btnMA20, &QPushButton::clicked, this, &KLineWidget::onMA20Clicked);
    m_btnMA20->move(250, 10);
    m_btnMA20->resize(45, 25);
    m_btnMA20->show();

    QHBoxLayout *toolbarLayout = new QHBoxLayout();
    toolbarLayout->setSpacing(5);
    toolbarLayout->setContentsMargins(5, 5, 5, 5);

    // 添加标题 HJN
    QLabel *titleLabel = new QLabel(QStringLiteral(""), this);
    titleLabel->setStyleSheet("color: white; font-size: 14px; font-weight: bold;");
    toolbarLayout->addWidget(titleLabel);

    toolbarLayout->addStretch();

    // 添加所有按钮到布局
    // ... 添加按钮

    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addLayout(toolbarLayout);
    mainLayout->addStretch();

}

KLineWidget::~KLineWidget()
{
}

void KLineWidget::updateCandleWidthSettings()
{
    int count = m_visibleCount;
    if (count <= 0) return;

    double candleWidth = (double)m_chartWidth / count;

    // ✅ 自动调整宽度比例
    if (count > 300) {
        m_candleWidthRatio = 0.4;
    } else if (count > 150) {
        m_candleWidthRatio = 0.5;
    } else if (count > 50) {
        m_candleWidthRatio = 0.6;
    } else {
        m_candleWidthRatio = 0.7;
    }
}

void KLineWidget::setKLineData(KLineArray* data)
{
    m_klineData = data;
    int totalCount = m_klineData->count;
    m_visibleCount = std::min(150, totalCount);
    m_startIndex = totalCount - m_visibleCount;
    if (m_startIndex < 0) m_startIndex = 0;
    updatePriceRange();
    update();
}

void KLineWidget::setVisibleCount(int count)
{
    m_visibleCount = count;
    int totalCount = m_klineData ? m_klineData->count : 0;
    m_startIndex = totalCount - m_visibleCount;
    if (m_startIndex < 0) m_startIndex = 0;
    updatePriceRange();
    update();
}

void KLineWidget::setShowMA(bool show, int period)
{
    m_showMA = show;
    m_maPeriod = period;

    if (m_btnMA5) m_btnMA5->setChecked(show && period == 5);
    if (m_btnMA10) m_btnMA10->setChecked(show && period == 10);
    if (m_btnMA20) m_btnMA20->setChecked(show && period == 20);

    update();
}

void KLineWidget::setChartType(int type)
{
    m_chartType = type;
    update();
}

void KLineWidget::onZoomInClicked()
{
    int totalCount = m_klineData->count;
    int newCount = std::max(10, m_visibleCount - 20);
    int centerOffset = m_startIndex + m_visibleCount / 2;
    m_visibleCount = newCount;
    m_startIndex = centerOffset - m_visibleCount / 2;
    if (m_startIndex < 0) m_startIndex = 0;
    if (m_startIndex + m_visibleCount > totalCount) {
        m_startIndex = totalCount - m_visibleCount;
        if (m_startIndex < 0) m_startIndex = 0;
    }
    updatePriceRange();
    update();
}

void KLineWidget::onZoomOutClicked()
{
    int totalCount = m_klineData->count;
    int newCount = std::min(totalCount, m_visibleCount + 20);
    int centerOffset = m_startIndex + m_visibleCount / 2;
    m_visibleCount = newCount;
    m_startIndex = centerOffset - m_visibleCount / 2;
    if (m_startIndex < 0) m_startIndex = 0;
    if (m_startIndex + m_visibleCount > totalCount) {
        m_startIndex = totalCount - m_visibleCount;
        if (m_startIndex < 0) m_startIndex = 0;
    }
    updatePriceRange();
    update();
}

void KLineWidget::onResetViewClicked()
{
    int totalCount = m_klineData ? m_klineData->count : 0;
    m_visibleCount = std::min(150, totalCount);
    m_startIndex = totalCount - m_visibleCount;
    if (m_startIndex < 0) m_startIndex = 0;
    updatePriceRange();
    update();
}

void KLineWidget::onMA5Clicked()
{
    bool checked = m_btnMA5->isChecked();
    if (checked) {
        m_maPeriod = 5;
        m_showMA = true;
    } else {
        if (!m_btnMA10->isChecked() && !m_btnMA20->isChecked()) {
            m_showMA = false;
        }
    }
    update();
}

void KLineWidget::onMA10Clicked()
{
    bool checked = m_btnMA10->isChecked();
    if (checked) {
        m_maPeriod = 10;
        m_showMA = true;
    } else {
        if (!m_btnMA5->isChecked() && !m_btnMA20->isChecked()) {
            m_showMA = false;
        }
    }
    update();
}

void KLineWidget::onMA20Clicked()
{
    bool checked = m_btnMA20->isChecked();
    if (checked) {
        m_maPeriod = 20;
        m_showMA = true;
    } else {
        if (!m_btnMA5->isChecked() && !m_btnMA10->isChecked()) {
            m_showMA = false;
        }
    }
    update();
}

void KLineWidget::updatePriceRange()
{
    if (!m_klineData || m_klineData->count == 0) {
        m_minPrice = 0;
        m_maxPrice = 0;
        return;
    }

    int totalCount = m_klineData->count;
    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }

    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }
    if (count <= 0) {
        m_minPrice = 0;
        m_maxPrice = 0;
        return;
    }

    // ✅ 使用有效数据计算范围
    m_minPrice = DBL_MAX;
    m_maxPrice = -DBL_MAX;
    bool hasValidData = false;

    for (int i = startIndex; i < startIndex + count && i < totalCount; i++) {
        KLineData& kline = m_klineData->data[i];

        // 获取有效价格
        double validLow = (kline.low != 0) ? kline.low : std::min(kline.open, kline.close);
        double validHigh = (kline.high != 0) ? kline.high : std::max(kline.open, kline.close);

        if (validLow == 0 && validHigh == 0) continue;

        if (!hasValidData) {
            m_minPrice = validLow;
            m_maxPrice = validHigh;
            hasValidData = true;
        } else {
            m_minPrice = std::min(m_minPrice, validLow);
            m_maxPrice = std::max(m_maxPrice, validHigh);
        }
    }

    if (!hasValidData) {
        m_minPrice = 0;
        m_maxPrice = 100;
        return;
    }

    // ✅ 自适应 padding
    double range = m_maxPrice - m_minPrice;
    if (range < 0.0001) {
        // 价格几乎相同，基于价格扩展
        double center = (m_maxPrice + m_minPrice) / 2;
        double extendSize = std::max(1.0, std::abs(center) * 0.05);
        m_minPrice = center - extendSize;
        m_maxPrice = center + extendSize;
    } else {
        // ✅ 根据价格范围调整 padding
        double paddingRatio = m_padding;
        if (range < 1.0) {
            paddingRatio = 0.2;   // 小范围用大 padding
        } else if (range < 100) {
            paddingRatio = 0.15;  // 中等范围
        } else {
            paddingRatio = 0.08;  // 大范围
        }

        m_minPrice -= range * paddingRatio;
        m_maxPrice += range * paddingRatio;
    }
}

void KLineWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::TextAntialiasing);

    m_chartWidth = width() - m_leftMargin - m_rightMargin;
    m_chartHeight = height() - m_topMargin - m_bottomMargin;

    if (!m_klineData || m_klineData->count == 0) {
        painter.setPen(QColor(200, 200, 200));
        painter.drawText(rect(), Qt::AlignCenter, "没有数据");
        return;
    }

    drawBackground(painter);

    switch (m_chartType) {
    case CANDLESTICK:
        drawKLineChart(painter);
        break;
    case OHLC:
        drawOHLC(painter);
        break;
    case LINE:
        drawLineChart(painter);
        break;
    default:
        drawKLineChart(painter);
        break;
    }

    drawMA(painter);
    drawPriceAxis(painter);

    if (m_showCrosshair) {
        drawCrosshair(painter);
    }
}

void KLineWidget::drawBackground(QPainter& painter)
{
    painter.fillRect(rect(), QColor(30, 30, 35));

    painter.setPen(QPen(QColor(50, 50, 55), 1));
    painter.drawRect(m_leftMargin, m_topMargin, m_chartWidth, m_chartHeight);

    painter.setPen(QPen(QColor(40, 40, 45), 1, Qt::DashLine));
    for (int i = 0; i < 5; i++) {
        int y = m_topMargin + m_chartHeight * i / 4;
        painter.drawLine(m_leftMargin, y, m_leftMargin + m_chartWidth, y);
    }
}

// ========== 蜡烛图（无影线） ==========
void KLineWidget::drawKLineChart(QPainter& painter)
{
    int totalCount = m_klineData->count;
    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }
    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }
    if (count <= 0) return;

    // ✅ 自适应 K 线宽度
    double candleWidth = (double)m_chartWidth / count;

    // ✅ 动态限制：根据屏幕宽度自适应
    // 如果宽度小于 3px，用线代替矩形（避免像素挤压）
    bool useLineMode = (candleWidth < 3.0);

    // ✅ 计算 K 线宽度比例（根据显示数量自动调整）
    double widthRatio = 0.6;
    if (count > 200) {
        widthRatio = 0.4;  // 数量多时变细
    } else if (count > 100) {
        widthRatio = 0.5;  // 中等数量
    } else {
        widthRatio = 0.7;  // 数量少时变粗
    }

    // ✅ 限制最小/最大宽度
    int rectWidth = (int)(candleWidth * widthRatio);
    if (rectWidth < 1) rectWidth = 1;
    if (rectWidth > 30) rectWidth = 30;

    for (int i = 0; i < count; i++) {
        KLineData kline = kline_array_get(m_klineData, startIndex + i);
        if (kline.close == 0) continue;

        int x = m_leftMargin + (int)(i * candleWidth + candleWidth / 2);
        int yOpen = priceToY(kline.open);
        int yClose = priceToY(kline.close);
        int yHigh = priceToY(kline.high);
        int yLow = priceToY(kline.low);

        bool isBullish = kline.close >= kline.open;
        QColor color = isBullish ? QColor(255, 70, 70) : QColor(70, 210, 70);

        // ✅ 如果 K 线太细，用线模式
        if (useLineMode) {
            painter.setPen(QPen(color, 1));
            painter.drawLine(x, yHigh, x, yLow);
            continue;
        }

        // ✅ 绘制实体
        int rectTop = std::min(yOpen, yClose);
        int rectBottom = std::max(yOpen, yClose);
        QRect rect(x - rectWidth/2, rectTop, rectWidth, rectBottom - rectTop);

        // 确保矩形至少 1px 高度
        if (rect.height() < 1) rect.setHeight(1);

        painter.fillRect(rect, QBrush(color));
        painter.setPen(QPen(color, 1));
        painter.drawRect(rect);

        // ✅ 绘制影线（如果存在）
        if (yHigh != yLow && std::abs(yHigh - yLow) > 2) {
            painter.setPen(QPen(color, 1));
            painter.drawLine(x, yHigh, x, yLow);
        }
    }
}
// ========== 美国线（保留影线） ==========
void KLineWidget::drawOHLC(QPainter& painter)
{
    int totalCount = m_klineData->count;
    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }
    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }
    if (count <= 0) return;

    double candleWidth = (double)m_chartWidth / count;
    if (candleWidth > 20) candleWidth = 20;

    for (int i = 0; i < count; i++) {
        KLineData kline = kline_array_get(m_klineData, startIndex + i);
        if (kline.close == 0) continue;

        int x = m_leftMargin + (int)(i * candleWidth + candleWidth / 2);
        int yOpen = priceToY(kline.open);
        int yHigh = priceToY(kline.high);
        int yLow = priceToY(kline.low);
        int yClose = priceToY(kline.close);

        bool isBullish = kline.close >= kline.open;
        QColor color = isBullish ? QColor(255, 70, 70) : QColor(70, 210, 70);

        painter.setPen(QPen(color, 1));
        painter.drawLine(x, yHigh, x, yLow);

        int tickWidth = (int)(candleWidth * 0.3);
        if (tickWidth < 3) tickWidth = 3;
        painter.drawLine(x - tickWidth, yOpen, x, yOpen);
        painter.drawLine(x, yClose, x + tickWidth, yClose);
    }
}

void KLineWidget::drawLineChart(QPainter& painter)
{
    int totalCount = m_klineData->count;
    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }
    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }
    if (count < 2) return;

    double candleWidth = (double)m_chartWidth / count;
    if (candleWidth > 20) candleWidth = 20;

    painter.setPen(QPen(QColor(255, 200, 50), 2));

    QVector<QPoint> points;
    for (int i = 0; i < count; i++) {
        KLineData kline = kline_array_get(m_klineData, startIndex + i);
        if (kline.close == 0) continue;

        int x = m_leftMargin + (int)(i * candleWidth + candleWidth / 2);
        int y = priceToY(kline.close);
        points.append(QPoint(x, y));
    }

    if (points.size() > 1) {
        painter.drawPolyline(points.data(), points.size());
    }

    painter.setPen(QPen(QColor(255, 200, 50), 4));
    for (const QPoint& p : points) {
        painter.drawPoint(p);
    }
}

// 在 kline_widget.cpp 中
void KLineWidget::drawMA(QPainter& painter)
{
    // ✅ 增加更多检查
    if (!m_showMA || m_maPeriod <= 0) {
        return;
    }

    if (!m_klineData || m_klineData->count == 0) {
        return;
    }

    int totalCount = m_klineData->count;
    if (totalCount < m_maPeriod) {
        // 数据不足，无法画均线
        return;
    }

    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;

    // ✅ 确保 startIndex 在有效范围内
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }

    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }

    // ✅ 检查是否有足够的数据绘制均线
    if (count < m_maPeriod) {
        return;
    }

    double candleWidth = (double)m_chartWidth / count;
    if (candleWidth > 20) candleWidth = 20;
    if (candleWidth < 1) candleWidth = 1;

    // ✅ 使用不同颜色绘制均线
    QColor maColor = QColor(255, 200, 50);

    // ✅ 根据周期选择不同颜色
    if (m_maPeriod == 5) maColor = QColor(255, 200, 50);      // 金色
    else if (m_maPeriod == 10) maColor = QColor(100, 200, 255); // 天蓝
    else if (m_maPeriod == 20) maColor = QColor(255, 150, 255); // 粉色
    else if (m_maPeriod == 30) maColor = QColor(150, 255, 150); // 浅绿

    painter.setPen(QPen(maColor, 1.5));

    QVector<QPoint> points;

    // ✅ 从 startIndex + maPeriod - 1 开始计算
    int startDrawIndex = startIndex + m_maPeriod - 1;
    for (int i = startDrawIndex; i < startIndex + count; i++) {
        // ✅ 检查索引有效性
        if (i >= totalCount) break;

        double ma = kline_calculate_ma(m_klineData, i, m_maPeriod);

        // ✅ 检查计算结果有效性
        if (1) {  // 合理的价格范围  ma > 0 && ma < 1000000
            int x = m_leftMargin + (int)((i - startIndex) * candleWidth + candleWidth / 2);
            int y = priceToY(ma);

            // ✅ 检查坐标有效性
            if (x >= m_leftMargin && x <= m_leftMargin + m_chartWidth &&
                y >= m_topMargin && y <= m_topMargin + m_chartHeight) {
                points.append(QPoint(x, y));
            }
        }
    }

    if (points.size() > 1) {
        painter.drawPolyline(points.data(), points.size());

        // ✅ 可选：在均线末端显示数值
        QFont font = painter.font();
        font.setPointSize(8);
        painter.setFont(font);
        painter.setPen(QPen(maColor, 1));

        QPoint lastPoint = points.last();
        QString label = QString("MA%1: %2").arg(m_maPeriod).arg(kline_calculate_ma(
                                                                    m_klineData, startIndex + count - 1, m_maPeriod), 0, 'f', 2);
        painter.drawText(lastPoint.x() + 5, lastPoint.y() - 5, label);
    }
}

void KLineWidget::drawPriceAxis(QPainter& painter)
{
    if (m_maxPrice == m_minPrice) return;

    painter.setPen(QColor(200, 200, 200));
    QFont font = painter.font();
    font.setPointSize(9);
    painter.setFont(font);

    for (int i = 0; i < 5; i++) {
        double price = m_minPrice + (m_maxPrice - m_minPrice) * (1.0 - i / 4.0);
        int y = m_topMargin + m_chartHeight * i / 4;

        QString label = QString::number(price, 'f', 2);
        painter.drawText(5, y + 4, label);
    }
}

void KLineWidget::drawCrosshair(QPainter& painter)
{
    int x = m_mouseX;
    int y = m_mouseY;

    if (x < m_leftMargin || x > m_leftMargin + m_chartWidth) return;
    if (y < m_topMargin || y > m_topMargin + m_chartHeight) return;

    int totalCount = m_klineData->count;
    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }
    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }
    if (count <= 0) return;

    double candleWidth = (double)m_chartWidth / count;
    if (candleWidth > 20) candleWidth = 20;

    int index = startIndex + (int)((x - m_leftMargin) / candleWidth);
    if (index < 0) index = 0;
    if (index >= m_klineData->count) index = m_klineData->count - 1;

    KLineData kline = kline_array_get(m_klineData, index);
    if (kline.close == 0) return;

    // 十字线
    painter.setPen(QPen(QColor(200, 200, 200, 120), 1, Qt::DashLine));
    painter.drawLine(m_leftMargin, y, m_leftMargin + m_chartWidth, y);
    painter.drawLine(x, m_topMargin, x, m_topMargin + m_chartHeight);

    // 交叉点小圆点
    painter.setPen(QPen(QColor(255, 255, 100), 2));
    painter.setBrush(QBrush(QColor(255, 255, 100, 150)));
    painter.drawEllipse(QPoint(x, y), 4, 4);

    // 计算信息框位置
    int infoWidth = 280;
    int infoHeight = 130;
    int infoX, infoY;

    if (x > width() / 2) {
        infoX = x - infoWidth - 15;
    } else {
        infoX = x + 15;
    }

    if (y > height() / 2) {
        infoY = y - infoHeight - 10;
    } else {
        infoY = y + 10;
    }

    if (infoX < 10) infoX = 10;
    if (infoY < 10) infoY = 10;
    if (infoX + infoWidth > width() - 10) infoX = width() - infoWidth - 10;
    if (infoY + infoHeight > height() - 10) infoY = height() - infoHeight - 10;

    // 信息框
    QRect infoRect(infoX, infoY, infoWidth, infoHeight);
    painter.setPen(QPen(QColor(60, 60, 80), 1));
    painter.setBrush(QBrush(QColor(20, 20, 35, 230)));
    painter.drawRoundedRect(infoRect, 8, 8);

    // 标题
    painter.setPen(QColor(255, 200, 100));
    QFont font = painter.font();
    font.setPointSize(10);
    font.setBold(true);
    painter.setFont(font);
    painter.drawText(infoX + 10, infoY + 22, QString("📊 K线 #%1").arg(index));

    // 分隔线
    painter.setPen(QPen(QColor(80, 80, 100), 1));
    painter.drawLine(infoX + 10, infoY + 30, infoX + infoWidth - 10, infoY + 30);

    // K线详细信息
    font.setBold(false);
    font.setPointSize(10);
    painter.setFont(font);

    int lineY = infoY + 48;
    int col1X = infoX + 15;
    int col2X = infoX + 150;

    bool isBullish = kline.close >= kline.open;
    QColor priceColor = isBullish ? QColor(255, 100, 100) : QColor(100, 255, 100);

    painter.setPen(QColor(180, 180, 200));
    painter.drawText(col1X, lineY, "开盘价:");
    painter.drawText(col1X, lineY + 22, "最高价:");
    painter.drawText(col1X, lineY + 44, "最低价:");

    painter.setPen(priceColor);
    painter.drawText(col2X, lineY, QString::number(kline.open, 'f', 2));
    painter.drawText(col2X, lineY + 22, QString::number(kline.high, 'f', 2));
    painter.drawText(col2X, lineY + 44, QString::number(kline.low, 'f', 2));

    painter.setPen(QColor(255, 255, 255));
    painter.drawText(col1X, lineY + 66, "收盘价:");
    painter.setPen(priceColor);
    painter.drawText(col2X, lineY + 66, QString::number(kline.close, 'f', 2));

    double change = ((kline.close - kline.open) / kline.open) * 100;
    painter.setPen(QColor(180, 180, 200));
    painter.drawText(col1X, lineY + 88, "涨跌幅:");
    painter.setPen(change >= 0 ? QColor(255, 100, 100) : QColor(100, 255, 100));
   // painter.drawText(col2X, lineY + 88, QString("%1%2%").arg(change >= 0 ? "+" : "").arg(change, 0, 'f', 2));
    painter.drawText(col2X, lineY + 88, QString::number(kline.value, 'f', 2));

    // 价格标签
    painter.setPen(QColor(255, 255, 100, 200));
    painter.setBrush(QBrush(QColor(30, 30, 45, 200)));
    QRect priceRect(m_leftMargin + m_chartWidth + 5, y - 10, 60, 20);
    painter.drawRect(priceRect);
    painter.drawText(priceRect, Qt::AlignCenter, QString::number(kline.close, 'f', 2));

    // 索引标签
    QRect indexRect(x - 20, m_topMargin + m_chartHeight + 5, 40, 18);
    painter.drawRect(indexRect);
    painter.drawText(indexRect, Qt::AlignCenter, QString("#%1").arg(index));
}

int KLineWidget::priceToY(double price)
{
    if (m_maxPrice == m_minPrice) return m_topMargin + m_chartHeight / 2;
    double ratio = (price - m_minPrice) / (m_maxPrice - m_minPrice);
    return m_topMargin + (int)(m_chartHeight * (1.0 - ratio));
}

int KLineWidget::indexToX(int index)
{
    int totalCount = m_klineData->count;
    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }
    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }
    if (count <= 0) return -1;

    double candleWidth = (double)m_chartWidth / count;
    if (candleWidth > 20) candleWidth = 20;

    if (index < startIndex || index >= startIndex + count) return -1;
    return m_leftMargin + (int)((index - startIndex) * candleWidth + candleWidth / 2);
}

int KLineWidget::xToIndex(int x)
{
    int totalCount = m_klineData->count;
    int startIndex = m_startIndex;
    if (startIndex < 0) startIndex = 0;
    if (startIndex + m_visibleCount > totalCount) {
        startIndex = totalCount - m_visibleCount;
        if (startIndex < 0) startIndex = 0;
        m_startIndex = startIndex;
    }
    int count = m_visibleCount;
    if (startIndex + count > totalCount) {
        count = totalCount - startIndex;
    }
    if (count <= 0) return -1;

    double candleWidth = (double)m_chartWidth / count;
    if (candleWidth > 20) candleWidth = 20;
    int index = startIndex + (int)((x - m_leftMargin) / candleWidth);
    if (index < 0) index = 0;
    if (index >= m_klineData->count) index = m_klineData->count - 1;
    return index;
}

void KLineWidget::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);

    // ✅ 窗口大小变化时，更新图表尺寸
    m_chartWidth = width() - m_leftMargin - m_rightMargin;
    m_chartHeight = height() - m_topMargin - m_bottomMargin;

    // ✅ 如果窗口太小，调整边距
    if (m_chartWidth < 200) {
        m_leftMargin = 20;
        m_rightMargin = 10;
        m_chartWidth = width() - m_leftMargin - m_rightMargin;
    }

    // ✅ 重新计算价格范围（可能因为宽度变化需要重新采样）
    // updatePriceRange();  // 如果数据没变，不需要重新计算

    // ✅ 更新视图
    update();
}

void KLineWidget::wheelEvent(QWheelEvent *event)
{
    int delta = event->angleDelta().y();
    int totalCount = m_klineData->count;

    if (delta > 0) {
        int newCount = std::max(10, m_visibleCount - 10);
        int centerOffset = m_startIndex + m_visibleCount / 2;
        m_visibleCount = newCount;
        m_startIndex = centerOffset - m_visibleCount / 2;
        if (m_startIndex < 0) m_startIndex = 0;
        if (m_startIndex + m_visibleCount > totalCount) {
            m_startIndex = totalCount - m_visibleCount;
            if (m_startIndex < 0) m_startIndex = 0;
        }
    } else {
        int newCount = std::min(totalCount, m_visibleCount + 10);
        int centerOffset = m_startIndex + m_visibleCount / 2;
        m_visibleCount = newCount;
        m_startIndex = centerOffset - m_visibleCount / 2;
        if (m_startIndex < 0) m_startIndex = 0;
        if (m_startIndex + m_visibleCount > totalCount) {
            m_startIndex = totalCount - m_visibleCount;
            if (m_startIndex < 0) m_startIndex = 0;
        }
    }

    updatePriceRange();
    update();
}

void KLineWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton || event->button() == Qt::RightButton) {
        m_isDragging = true;
        m_dragStartX = event->x();
        m_dragStartIndex = m_startIndex;
    }

    m_showCrosshair = true;
    m_mouseX = event->x();
    m_mouseY = event->y();
    update();
}

void KLineWidget::mouseMoveEvent(QMouseEvent *event)
{
    m_mouseX = event->x();
    m_mouseY = event->y();
    m_showCrosshair = true;

    if (m_isDragging) {
        int deltaX = event->x() - m_dragStartX;

        if (std::abs(deltaX) > 3) {
            int totalCount = m_klineData->count;
            int count = m_visibleCount;
            if (count > totalCount) count = totalCount;
            if (count <= 0) return;

            double candleWidth = (double)m_chartWidth / count;
            if (candleWidth > 20) candleWidth = 20;

            int moveCount = (int)(-deltaX / candleWidth);

            if (moveCount != 0) {
                int newStartIndex = m_dragStartIndex + moveCount;
                newStartIndex = std::max(0, newStartIndex);
                newStartIndex = std::min(totalCount - m_visibleCount, newStartIndex);
                if (newStartIndex < 0) newStartIndex = 0;

                if (newStartIndex != m_startIndex) {
                    m_startIndex = newStartIndex;
                    updatePriceRange();
                    update();

                    m_dragStartX = event->x();
                    m_dragStartIndex = m_startIndex;
                }
            }
        }
    }

    update();
}

void KLineWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton || event->button() == Qt::RightButton) {
        m_isDragging = false;
    }
}