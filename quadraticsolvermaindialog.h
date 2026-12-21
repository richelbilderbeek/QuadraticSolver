#ifndef QUADRATICSOLVERMAINDIALOG_H
#define QUADRATICSOLVERMAINDIALOG_H

#include <iosfwd>
#include <string>
#include <vector>

namespace ribi {

struct QuadraticSolverMainDialog
{
  QuadraticSolverMainDialog();

  ///Asks the user for the coefficients and shows the solutions,
  ///until the user quits or there is no more input
  void Execute(std::istream& is, std::ostream& os) const noexcept;

  ///Calculates all solutions from the quadratic equation,
  ///y = a.x.x + b.x + c
  ///From http://www.richelbilderbeek.nl/CppSolveQuadratic.htm
  static const std::vector<double> SolveQuadratic(
    const double a, const double b, const double c);

  private:
  ///Read lines until one starts with a number.
  ///Returns false if there is no more input
  static bool AskUserForDouble(std::istream& is, double& value) noexcept;
};

} //~namespace ribi

#endif // QUADRATICSOLVERMAINDIALOG_H
