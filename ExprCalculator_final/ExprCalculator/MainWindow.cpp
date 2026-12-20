#include "MainWindow.h"
#include "Calculator.h"

#include <QApplication>
#include <QCloseEvent>
#include <QDir>
#include <QBrush>
#include <QButtonGroup>
#include <QColor>
#include <QGraphicsEllipseItem>
#include <QGraphicsLineItem>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QGraphicsView>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPen>
#include <QPushButton>
#include <QResizeEvent>
#include <QSizePolicy>
#include <QStandardPaths>
#include <QVBoxLayout>

#include <algorithm>
#include <exception>
using namespace std;

namespace {
// Graphics view that shrinks the scene to fit the window (so the whole tree is always visible).
class FitView : public QGraphicsView {
public:
    using QGraphicsView::QGraphicsView;
    void fit() {
        resetTransform();
        const QRectF r = sceneRect();
        if (!r.isEmpty() && (r.width() > viewport()->width() || r.height() > viewport()->height()))
            fitInView(r, Qt::KeepAspectRatio);
    }
protected:
    void resizeEvent(QResizeEvent* e) override {
        QGraphicsView::resizeEvent(e);
        fit();
    }
};

constexpr double kXGap = 76.0;    // horizontal distance between consecutive nodes (in-order)
constexpr double kYGap = 90.0;    // vertical distance between levels
constexpr double kNodeH = 46.0;   // node height

// ---- clean modern dark theme ----
const char* kStyleSheet = R"(
QWidget#central { background: #111318; }
QWidget { color: #e6e8ee; font-size: 14px; }
QLabel { background: transparent; }
QLabel#heading { font-size: 20px; font-weight: 600; }
QLabel#caption { color: #8b92a5; font-size: 12px; }
QLabel#status  { color: #ff7a85; }

QLineEdit {
    background: #1a1d25; border: 1px solid #2c313d; border-radius: 8px;
    padding: 8px 10px; selection-background-color: #4f7cff;
}
QLineEdit:focus { border-color: #4f7cff; }
QLineEdit#input  { font-size: 18px; padding: 12px; }
QLineEdit#result { font-size: 30px; font-weight: 600; color: #6ee7b7; }

QPushButton { background: #232733; border: none; border-radius: 8px; padding: 10px; }
QPushButton:hover   { background: #2e3342; }
QPushButton:pressed { background: #3a4053; }
QPushButton#op      { color: #8fabff; }
QPushButton#primary { background: #4f7cff; color: #ffffff; font-weight: 600; }
QPushButton#primary:hover { background: #6890ff; }
QPushButton#mode:checked  { background: #4f7cff; color: #ffffff; }

QListWidget, QGraphicsView { background: #1a1d25; border: 1px solid #2c313d; border-radius: 8px; }
QListWidget::item { padding: 6px 8px; }
QListWidget::item:hover    { background: #232733; }
QListWidget::item:selected { background: #2e3342; color: #e6e8ee; }
)";

// Where the binary history file lives: inside the project folder (the build system passes
// its path in HISTORY_DIR). If that is not available, fall back to the per-user app data folder.
filesystem::path historyFilePath() {
#ifdef HISTORY_DIR
    const QString dir = QString::fromUtf8(HISTORY_DIR);
#else
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
#endif
    QDir().mkpath(dir);
    return filesystem::path(dir.toStdU16String()) / "history.bin";
}
} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), m_historyFile(historyFilePath()) {
    setWindowTitle(QStringLiteral("Expression Calculator - Infix / Postfix / Prefix"));
    resize(1200, 820);

    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("central"));
    central->setStyleSheet(QString::fromUtf8(kStyleSheet));
    auto* mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(20);

    auto makeLabel = [](const QString& text, const char* name = "caption") {
        auto* l = new QLabel(text);
        l->setObjectName(QLatin1String(name));
        return l;
    };
    // Buttons never take focus, so the text cursor stays in the input box.
    auto makeButton = [](const QString& text, const char* name = "") {
        auto* b = new QPushButton(text);
        b->setObjectName(QLatin1String(name));
        b->setFocusPolicy(Qt::NoFocus);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    };

    // ======== left column: input, keypad, history ========
    auto* leftPanel = new QWidget;
    leftPanel->setFixedWidth(380);
    auto* left = new QVBoxLayout(leftPanel);
    left->setContentsMargins(0, 0, 0, 0);
    left->setSpacing(10);
    left->addWidget(makeLabel(QStringLiteral("Expression Calculator"), "heading"));

    auto* modeRow = new QHBoxLayout;
    modeRow->setSpacing(6);
    m_mode = new QButtonGroup(this);
    const char* modes[] = {"Infix", "Postfix", "Prefix"};
    for (int i = 0; i < 3; ++i) {
        auto* b = makeButton(QLatin1String(modes[i]), "mode");
        b->setCheckable(true);
        m_mode->addButton(b, i);
        modeRow->addWidget(b);
        connect(b, &QPushButton::clicked, this, [this, i]() { onModeChanged(i); });
    }
    m_mode->button(0)->setChecked(true);
    left->addLayout(modeRow);

    m_input = new QLineEdit;
    m_input->setObjectName(QStringLiteral("input"));
    m_input->setClearButtonEnabled(true);
    left->addWidget(m_input);

    m_status = makeLabel(QString(), "status");
    m_status->setWordWrap(true);
    left->addWidget(m_status);

    auto* pad = new QGridLayout;
    pad->setSpacing(6);
    const char* keys[4][5] = {
        {"7", "8", "9", "/", "("},
        {"4", "5", "6", "*", ")"},
        {"1", "2", "3", "-", "^"},
        {"0", ".", "Space", "+", "Del"},
    };
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 5; ++col) {
            const QString key = QLatin1String(keys[row][col]);
            const bool isDigit = key.size() == 1 && (key.at(0).isDigit() || key == QLatin1String("."));
            auto* b = makeButton(key, isDigit ? "" : "op");
            pad->addWidget(b, row, col);
            connect(b, &QPushButton::clicked, this, [this, key]() {
                if (key == QLatin1String("Del"))
                    m_input->backspace();
                else if (key == QLatin1String("Space"))
                    m_input->insert(QStringLiteral(" "));
                else
                    m_input->insert(key);
                m_input->setFocus();
            });
        }
    }
    left->addLayout(pad);

    auto* actionRow = new QHBoxLayout;
    actionRow->setSpacing(6);
    auto* clearBtn = makeButton(QStringLiteral("Clear"));
    auto* calcBtn = makeButton(QStringLiteral("Calculate"), "primary");
    actionRow->addWidget(clearBtn, 1);
    actionRow->addWidget(calcBtn, 2);
    left->addLayout(actionRow);

    left->addWidget(makeLabel(QStringLiteral("History (click to reuse)")));
    m_history = new QListWidget;
    m_history->setFocusPolicy(Qt::NoFocus);
    left->addWidget(m_history, 1);
    mainLayout->addWidget(leftPanel);

    // ======== right column: result, notations, tree ========
    auto* right = new QVBoxLayout;
    right->setSpacing(8);
    auto makeOut = [right, makeLabel](const QString& title) {
        right->addWidget(makeLabel(title));
        auto* e = new QLineEdit;
        e->setReadOnly(true);
        right->addWidget(e);
        return e;
    };
    m_resultOut = makeOut(QStringLiteral("Result"));
    m_resultOut->setObjectName(QStringLiteral("result"));
    m_infixOut = makeOut(QStringLiteral("Infix"));
    m_postfixOut = makeOut(QStringLiteral("Postfix"));
    m_prefixOut = makeOut(QStringLiteral("Prefix"));

    right->addWidget(makeLabel(QStringLiteral("Expression tree")));
    m_scene = new QGraphicsScene(this);
    auto* view = new FitView(m_scene);
    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setRenderHint(QPainter::Antialiasing);
    m_view = view;
    right->addWidget(m_view, 1);
    mainLayout->addLayout(right, 1);

    setCentralWidget(central);

    connect(calcBtn, &QPushButton::clicked, this, &MainWindow::onCalculate);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClear);
    connect(m_input, &QLineEdit::returnPressed, this, &MainWindow::onCalculate);
    connect(m_history, &QListWidget::itemClicked, this, &MainWindow::onHistoryClicked,
            Qt::QueuedConnection);

    // Restore anything left in the history file (e.g. after a crash). Oldest first,
    // so the newest entry ends up on top of the list.
    for (const HistoryEntry& e : m_historyFile.load())
        addToHistory(QString::fromStdString(e.text), e.mode, QString::fromStdString(e.result));

    onModeChanged(0);
    m_input->setFocus();
}

void MainWindow::closeEvent(QCloseEvent* event) {
    m_history->clear();
    m_historyFile.clear();   // delete the binary history file
    event->accept();
}

void MainWindow::onModeChanged(int index) {
    switch (index) {
    case 0: m_input->setPlaceholderText(QStringLiteral("e.g. 3 + 56 * (2 - 1)  (max 2 digits per number)")); break;
    case 1: m_input->setPlaceholderText(QStringLiteral("e.g. 3 4 2 1 - * +  (use spaces)")); break;
    case 2: m_input->setPlaceholderText(QStringLiteral("e.g. + 3 * 4 - 2 1  (use spaces)")); break;
    }
}

void MainWindow::addToHistory(const QString& text, int mode, const QString& result) {
    // Move a repeated expression to the top instead of listing it twice.
    for (int i = m_history->count() - 1; i >= 0; --i) {
        const QListWidgetItem* old = m_history->item(i);
        if (old->data(Qt::UserRole).toString() == text && old->data(Qt::UserRole + 1).toInt() == mode)
            delete m_history->takeItem(i);
    }
    auto* item = new QListWidgetItem(text + QStringLiteral("  =  ") + result);
    item->setData(Qt::UserRole, text);
    item->setData(Qt::UserRole + 1, mode);
    m_history->insertItem(0, item);
}

void MainWindow::onHistoryClicked(QListWidgetItem* item) {
    // Copy first: onCalculate() moves this entry, which deletes the item.
    const QString text = item->data(Qt::UserRole).toString();
    const int mode = item->data(Qt::UserRole + 1).toInt();
    m_mode->button(mode)->setChecked(true);
    onModeChanged(mode);
    m_input->setText(text);
    onCalculate();
}

void MainWindow::clearOutputs() {
    m_infixOut->clear();
    m_postfixOut->clear();
    m_prefixOut->clear();
    m_resultOut->clear();
    m_scene->clear();
}

void MainWindow::onClear() {
    m_input->clear();
    m_status->clear();
    clearOutputs();
    m_tree.clear();
    m_input->setFocus();
}

void MainWindow::onCalculate() {
    const QString text = m_input->text().trimmed();
    if (text.isEmpty()) {
        clearOutputs();
        m_status->setText(QStringLiteral("Please enter an expression."));
        return;
    }

    try {
        const Notation mode = static_cast<Notation>(m_mode->checkedId());
        const CalcResult r = Calculator::calculate(text.toStdString(), mode, m_tree);

        m_infixOut->setText(QString::fromStdString(r.infix));
        m_postfixOut->setText(QString::fromStdString(r.postfix));
        m_prefixOut->setText(QString::fromStdString(r.prefix));
        m_resultOut->setText(QString::fromStdString(Calculator::formatNumber(r.value)));
        m_status->clear();
        drawTree();
        addToHistory(text, m_mode->checkedId(), m_resultOut->text());

        HistoryEntry entry;
        entry.text = text.toStdString();
        entry.mode = static_cast<uint8_t>(m_mode->checkedId());
        entry.result = m_resultOut->text().toStdString();
        m_historyFile.append(entry);
    } catch (const exception& e) {
        clearOutputs();
        m_status->setText(QStringLiteral("Error: ") + QString::fromUtf8(e.what()));
    }
}

void MainWindow::drawTree() {
    m_scene->clear();
    if (m_tree.empty())
        return;

    int counter = 0;
    drawNode(m_tree.root(), 0, counter);
    m_scene->setSceneRect(m_scene->itemsBoundingRect().adjusted(-30, -30, 30, 30));
    static_cast<FitView*>(m_view)->fit();
}

// In-order traversal gives each node its own x slot, so nodes never overlap.
// Returns the center position of the drawn node so the parent can connect to it.
QPointF MainWindow::drawNode(const TreeNode* node, int depth, int& counter) {
    QPointF leftPos, rightPos;

    if (node->left)
        leftPos = drawNode(node->left, depth + 1, counter);

    const QPointF me(counter * kXGap, depth * kYGap);
    ++counter;

    if (node->right)
        rightPos = drawNode(node->right, depth + 1, counter);

    const QPen edgePen(QColor("#4a5163"), 2);
    if (node->left)
        m_scene->addLine(QLineF(me, leftPos), edgePen)->setZValue(0);
    if (node->right)
        m_scene->addLine(QLineF(me, rightPos), edgePen)->setZValue(0);

    const bool isOp = (node->left != nullptr);
    QFont nodeFont = QApplication::font();
    nodeFont.setPixelSize(15);
    auto* label = m_scene->addText(QString::fromStdString(node->value), nodeFont);
    label->setDefaultTextColor(QColor("#111318"));
    const QRectF tb = label->boundingRect();

    const double w = max(kNodeH, tb.width() + 14.0);
    QColor fill("#c9d1e3");   // numbers
    if (isOp) {
        const string& v = node->value;
        fill = (v == "+" || v == "-") ? QColor("#8fabff") : (v == "^") ? QColor("#6ee7b7") : QColor("#f5c46b");
    }
    auto* circle = m_scene->addEllipse(me.x() - w / 2, me.y() - kNodeH / 2, w, kNodeH,
                                       QPen(Qt::NoPen), QBrush(fill));
    circle->setZValue(1);
    label->setPos(me.x() - tb.width() / 2, me.y() - tb.height() / 2);
    label->setZValue(2);

    return me;
}
