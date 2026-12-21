#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wunused-local-typedefs"
#include "quadraticsolvermaindialog.h"

#include <cmath>
#include <iostream>
#include <iterator>
#include <sstream>


#pragma GCC diagnostic pop

ribi::QuadraticSolverMainDialog::QuadraticSolverMainDialog()
{

}

bool ribi::QuadraticSolverMainDialog::AskUserForDouble(std::istream& is, double& value) noexcept
{
  std::string s;
  while (std::getline(is, s))
  {
    std::istringstream i(s);
    if (i >> value) return true;
  }
  return false;
}

void ribi::QuadraticSolverMainDialog::Execute(std::istream& is, std::ostream& os) const noexcept
{
  while (1)
  {
    double a = 0.0;
    double b = 0.0;
    double c = 0.0;
    os << "Please enter a value for a" << std::endl;
    if (!AskUserForDouble(is, a)) return;
    os << "Please enter a value for b" << std::endl;
    if (!AskUserForDouble(is, b)) return;
    os << "Please enter a value for c" << std::endl;
    if (!AskUserForDouble(is, c)) return;
    os << "Solutions of this quadratic equations are:" << std::endl;
    const std::vector<double> v = ribi::QuadraticSolverMainDialog::SolveQuadratic(a,b,c);
    std::copy(v.begin(),v.end(),std::ostream_iterator<double>(os," "));
    if (v.empty())
      os << "None..." << std::endl;
    else
      os << std::endl;
    os << "Type 'q' to quit, anything else to continue." << std::endl;
    std::string quit;
    if (!std::getline(is, quit) || quit == "q" || quit == "Q") return;
  }
}

const std::vector<double> ribi::QuadraticSolverMainDialog::SolveQuadratic(
  const double a, const double b, const double c)
{
  if (a == 0.0)
  {
    if (b == 0.0)
      return std::vector<double>(1,0.0);
    else
      return std::vector<double>(1,c/b);
  }
  const double d = (b * b) - (4.0 * a * c);
  if (d < 0.0)
    return std::vector<double>();
  if (d == 0.0)
    return std::vector<double>(1,-b/(2.0*a));
  const double rD = std::sqrt(d);
  std::vector<double> solutions;
  solutions.reserve(2);
  solutions.push_back((-b + rD)/(2.0 * a));
  solutions.push_back((-b - rD)/(2.0 * a));
  return solutions;
}


