// Tests all classes and dialogs, used to measure the code coverage
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include <QApplication>
#include <QDoubleSpinBox>
#include <QKeyEvent>
#include <QTextEdit>
#include <QPushButton>
#include <QTimer>

#include "qtquadraticsolvermaindialog.h"
#include "qtquadraticsolvermenudialog.h"
#include "quadraticsolvermaindialog.h"
#include "quadraticsolvermenudialog.h"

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

void test_solve_quadratic()
{
  using ribi::QuadraticSolverMainDialog;
  // x^2 - 1 = 0 has solutions 1 and -1
  check(QuadraticSolverMainDialog::SolveQuadratic(1.0, 0.0, -1.0) == std::vector<double>( {1.0, -1.0} ), "Two solutions");
  // x^2 = 0 has solution 0
  check(QuadraticSolverMainDialog::SolveQuadratic(1.0, 0.0, 0.0) == std::vector<double>( {0.0} ), "One solution");
  // x^2 + 1 = 0 has no real solutions
  check(QuadraticSolverMainDialog::SolveQuadratic(1.0, 0.0, 1.0).empty(), "No solutions");
  // 2x + 4 = 0, as solved by the current code
  check(QuadraticSolverMainDialog::SolveQuadratic(0.0, 2.0, 4.0).size() == 1, "Linear equation");
  check(QuadraticSolverMainDialog::SolveQuadratic(0.0, 0.0, 4.0).size() == 1, "Constant equation");
}

std::string execute(const std::string& input)
{
  std::istringstream is(input);
  std::ostringstream os;
  ribi::QuadraticSolverMainDialog().Execute(is, os);
  return os.str();
}

void test_main_dialog_execute()
{
  // Two equations, with a line that is not a number in between
  const std::string out = execute("1\nnot a number\n0\n-1\nagain\n1\n0\n1\nq\n");
  check(out.find("1 -1") != std::string::npos, "Show the two solutions");
  check(out.find("None...") != std::string::npos, "Show that there are no solutions");
  // The input may end at any moment
  check(execute("").find("value for a") != std::string::npos, "No input for a");
  check(execute("1\n").find("value for b") != std::string::npos, "No input for b");
  check(execute("1\n2\n").find("value for c") != std::string::npos, "No input for c");
  check(execute("1\n0\n-1\n").find("Type 'q'") != std::string::npos, "No input to quit");
  check(execute("1\n0\n-1\nQ\n").find("Type 'q'") != std::string::npos, "Quit with Q");
}

void test_menu_dialog()
{
  ribi::QuadraticSolverMenuDialog d;
  for (const std::string arg: {"--about", "--help", "--history", "--licence", "--version"})
  {
    check(d.Execute( {"QuadraticSolver", arg} ) == 0, "Command-line argument " + arg);
  }
  // Without arguments, the user is asked for input
  std::istringstream empty_input;
  std::streambuf * const cin_buffer = std::cin.rdbuf(empty_input.rdbuf());
  check(d.Execute( {"QuadraticSolver"} ) == 0, "Run without arguments");
  std::cin.rdbuf(cin_buffer);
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
  timer->start(100);
}

void press_key(QWidget& w, const Qt::Key key)
{
  QKeyEvent e(QEvent::KeyPress, key, Qt::NoModifier);
  QApplication::sendEvent(&w, &e);
}

void test_qt_main_dialog()
{
  ribi::QtQuadraticSolverMainDialog d;
  d.show();
  d.findChild<QDoubleSpinBox*>("box_a")->setValue(1.0);
  d.findChild<QDoubleSpinBox*>("box_b")->setValue(2.0);
  d.findChild<QDoubleSpinBox*>("box_b")->setValue(0.0);
  d.findChild<QDoubleSpinBox*>("box_c")->setValue(-1.0);
  const std::string text = d.findChild<QTextEdit*>("text")->toPlainText().toStdString();
  check(text.find("Number of solutions: 2") != std::string::npos, "Show the number of solutions");
  press_key(d, Qt::Key_A);
  check(d.isVisible(), "Another key does not close the dialog");
  press_key(d, Qt::Key_Escape);
  check(!d.isVisible(), "Escape closes the dialog");
}

void test_qt_menu_dialog()
{
  ribi::QtQuadraticSolverMenuDialog d;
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
  test_solve_quadratic();
  test_main_dialog_execute();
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
