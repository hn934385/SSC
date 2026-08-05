#ifndef KLINE_WIDGET_H
#define KLINE_WIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include <QResizeEvent>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QPushButton>
#include "record_array.h"

#include "kline_core.h"

enum ChartType {
    CANDLESTICK = 0,
    OHLC = 1,
    LINE = 2
};

class KLineWidget : public QWidget {
    Q_OBJECT

public:
    explicit KLineWidget(QWidget *parent = nullptr);
    ~KLineWidget();

    void setKLineData(KLineArray* data);
    void setVisibleCount(int count);
    void setShowMA(bool show, int period = 5);
    void setChartType(int type);

    double m_minCandleWidth = 2.0;     // 最小 K 线宽度
    double m_maxCandleWidth = 30.0;    // 最大 K 线宽度
    double m_candleWidthRatio = 0.6;   // K 线宽度比例
    bool m_autoFitPriceRange = true;   // 自动调整价格范围

    void updateCandleWidthSettings();

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void onZoomInClicked();
    void onZoomOutClicked();
    void onResetViewClicked();
    void onMA5Clicked();
    void onMA10Clicked();
    void onMA20Clicked();

private:
    void drawBackground(QPainter& painter);
    void drawKLineChart(QPainter& painter);
    void drawOHLC(QPainter& painter);
    void drawLineChart(QPainter& painter);
    void drawMA(QPainter& painter);
    void drawPriceAxis(QPainter& painter);
    void drawCrosshair(QPainter& painter);

    int priceToY(double price);
    int indexToX(int index);
    int xToIndex(int x);
    void updatePriceRange();

private:
    KLineArray* m_klineData;
    int m_visibleCount;
    int m_startIndex;
    double m_minPrice;
    double m_maxPrice;
    double m_padding;

    bool m_showMA;
    int m_maPeriod;
    int m_chartType;

    int m_chartWidth;
    int m_chartHeight;
    int m_leftMargin;
    int m_rightMargin;
    int m_topMargin;
    int m_bottomMargin;

    bool m_isDragging;
    int m_dragStartX;
    int m_dragStartIndex;
    bool m_showCrosshair;
    int m_mouseX;
    int m_mouseY;

    QPushButton* m_btnZoomIn;
    QPushButton* m_btnZoomOut;
    QPushButton* m_btnResetView;
    QPushButton* m_btnMA5;
    QPushButton* m_btnMA10;
    QPushButton* m_btnMA20;
};

#endif // KLINE_WIDGET_H