// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <QApplication>
#include <QDoubleSpinBox>
#include <QKeyEvent>
#include <QPushButton>
#include <QSpinBox>
#include <QTimer>

#include "histogram.h"
#include "histogrammenudialog.h"
#include "qttesthistogrammaindialog.h"
#include "qttesthistogrammenudialog.h"

namespace {

int n_errors = 0;

void check(const bool condition, const std::string& description)
{
  if (!condition)
  {
    std::cerr << "Test failed: " << description << '\n';
    ++n_errors;
  }
}

void test_histogram()
{
  const Histogram h( {0.5, 1.5, 1.6, 3.9}, 0.0, 4.0, 4);
  const std::vector<HistogramCategory>& v = h.GetHistogram();
  check(v.size() == 4, "The histogram has the number of categories");
  check(v[1].GetCnt() == 2, "Values are counted");
  check(v[1].GetMin() == 1.0, "GetMin");
  check(v[1].GetMax() == 2.0, "GetMax");
  check(v[1].GetMid() == 1.5, "GetMid");
  HistogramCategory c(1.0, 2.0, 0);
  check(c.IsInRange(1.0), "The minimum is in range");
  check(!c.IsInRange(2.0), "The maximum is not in range");
  std::stringstream s;
  s << h;
  check(s.str() == "[0,1): 1\n[1,2): 2\n[2,3): 0\n[3,4): 1", "operator<<");
  std::stringstream t;
  t << Histogram( {}, 0.0, 1.0, 0);
  check(t.str().empty(), "An empty histogram shows nothing");
}

void test_menu_dialog()
{
  ribi::thst::MenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"Histogram", arg} ) == 0, "Command-line argument " + arg);
  }
  check(d.Execute( {"Histogram"} ) == 1, "Without arguments, show the help");
  check(d.Execute( {"Histogram", "a", "b", "c", "d"} ) == 1, "Too many arguments");
  check(d.Execute( {"Histogram", "a"} ) == 0, "An argument");
}

/// Close every modal dialog regularly, so that a modal dialog does not block the test
void close_modal_dialogs_regularly()
{
  QTimer * const timer = new QTimer(qApp);
  QObject::connect(timer, &QTimer::timeout, []()
    {
      if (QWidget * const w = QApplication::activeModalWidget()) { w->close(); }
    }
  );
  timer->start(200);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_main_dialog()
{
  ribi::thst::QtMainDialog d;
  QSpinBox * const box_n = d.findChild<QSpinBox*>("box_n");
  box_n->setValue(box_n->value() + 1);
  QDoubleSpinBox * const box_mean = d.findChild<QDoubleSpinBox*>("box_mean");
  box_mean->setValue(box_mean->value() + 1.0);
  QDoubleSpinBox * const box_stddev = d.findChild<QDoubleSpinBox*>("box_stddev");
  box_stddev->setValue(box_stddev->value() + 1.0);
}

void test_qt_menu_dialog()
{
  ribi::thst::QtMenuDialog d;
  d.show();
  d.findChild<QPushButton*>("button_about")->click();
  d.findChild<QPushButton*>("button_start")->click();
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the menu");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the menu");
  d.show();
  d.findChild<QPushButton*>("button_quit")->click();
  check(!d.isVisible(), "Quit closes the menu");
}

} //~namespace

int main(int argc, char * argv[])
{
  test_histogram();
  test_menu_dialog();

  QApplication app(argc, argv);
  close_modal_dialogs_regularly();
  test_qt_main_dialog();
  test_qt_menu_dialog();

  if (n_errors != 0)
  {
    std::cerr << n_errors << " test(s) failed\n";
    return EXIT_FAILURE;
  }
  std::cout << "All tests passed\n";
  return EXIT_SUCCESS;
}
