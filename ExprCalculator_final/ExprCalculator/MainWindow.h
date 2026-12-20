#pragma once

#include <QMainWindow>
#include <QPointF>

#include "ExprTree.h"
#include "HistoryFile.h"
using namespace std;

class QButtonGroup;
class QCloseEvent;
class QGraphicsScene;
class QGraphicsView;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    // Closing the program wipes the history (list + binary file).
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onCalculate();
    void onClear();
    void onModeChanged(int index);
    void onHistoryClicked(QListWidgetItem* item);

private:
    void clearOutputs();
    void addToHistory(const QString& text, int mode, const QString& result);
    void drawTree();
    QPointF drawNode(const TreeNode* node, int depth, int& counter);

    QLineEdit* m_input;
    QButtonGroup* m_mode;
    QListWidget* m_history;
    QLineEdit* m_infixOut;
    QLineEdit* m_postfixOut;
    QLineEdit* m_prefixOut;
    QLineEdit* m_resultOut;
    QLabel* m_status;
    QGraphicsScene* m_scene;
    QGraphicsView* m_view;

    ExprTree m_tree;
    HistoryFile m_historyFile;   // binary file that stores the history while the program runs
};
