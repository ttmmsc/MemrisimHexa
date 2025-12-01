#include"setting.h"

double max(double a, double b)
{
	if (a >= b)
		return a;
	else return b;
}
int max(int a, int b, int c)
{
	if (a < c)
		a = c;
	if (a >= b)
		return a;
	else return b;
}
int min(int a, int b, int c)
{
	return a < b ? (a < c ? a : c) : (b < c ? b : c);
}
double min(double a, double b)
{
	if (a <= b)
		return a;
	else return b;
}
std::vector<double> InvVector(std::vector<double>& a)
{
	int n = (int)a.size();
	std::vector<double> ans(n, 0);
	for (int i = 0; i < n; ++i)
	{
		ans[i] = -a[i];
	}
	return ans;
}
std::vector<double> MatrixMulVector(std::vector<std::vector<double>>& A, std::vector<double>& x)
{
	if (A.size() == 0) {
		std::cout << "MatrixMulVector Matrix error!" << std::endl;
	}
	int m = (int)A.size(), n = (int)A[0].size();
	if (x.size() != n) {
		std::cout << "MatrixMulVector vector error!" << std::endl;
	}
	std::vector<double> ans(m, 0);
	for (int i = 0; i < m; ++i)
	{
		for (int j = 0; j < n; ++j)
			ans[i] += A[i][j] * x[j];
	}
	return ans;
}

double Vector_aTa(std::vector<double>& a)
{
	int n = (int)a.size();
	double ans = 0;
	for (int i = 0; i < n; ++i)
	{
		ans += a[i] * a[i];
	}
	return ans;
}

double Vector_aTMa(std::vector<double>& a, std::vector<std::vector<double>>& M)
{
	int n = (int)a.size();
	if (n != M.size() || n != M[0].size()) {
		std::cout << "Vector_aTMa size error!" << std::endl;
	}
	double ans = 0;
	std::vector<double> temp(n, 0);
	for (int i = 0; i < n; ++i)
	{
		for (int j = 0; j < n; ++j)
			temp[i] += a[j] * M[j][i];
	}
	for (int i = 0; i < n; ++i)
	{
		ans += a[i] * temp[i];
	}
	return ans;
}

std::vector<double> VectorAdd(std::vector<double>& a, std::vector<double>& b,int mode)
{
	if (a.size() != b.size()) {
		std::cout << "VectorAdd vector error!" << std::endl;
	}
	int n = (int)a.size();
	std::vector<double> ans(n, 0);
	for (int i = 0; i < n; ++i)
	{
		if(mode) ans[i] = a[i] - b[i];
		else ans[i] = a[i] + b[i];
	}
	return ans;
}
double VectorLen(std::vector<double>& a)
{
	double ans = 0;
	for (auto& i : a) ans += i * i;
	return sqrt(ans);
}
double Vector_aTb(std::vector<double>& a, std::vector<double>& b)
{
	int n = (int)a.size();
	double ans = 0;
	for (int i = 0; i < n; ++i)
	{
		ans += a[i] * b[i];
	}
	return ans;
}
void Conjugate_Gradient(std::vector<std::vector<double>>& A, std::vector<double>& x, std::vector<double>& b)
{
	int n = (int)x.size();
	std::vector<double> Ax = MatrixMulVector(A, x);
	std::vector<double> p = VectorAdd(b, Ax, 1);
	std::vector<double> r = p;
	while (1)
	{
		if (VectorLen(r) < 1e-3) break;
		double rTr = Vector_aTa(r);
		double a = Vector_aTa(r) / Vector_aTMa(p, A);
		for (int i = 0; i < n; ++i)
		{
			x[i] = x[i] + a * p[i];
			for (int j = 0; j < n; ++j)
				r[i] -= a * A[i][j] * p[j];
		}
		double beta = Vector_aTa(r) / rTr;
		for (int i = 0; i < n; ++i)
		{
			p[i] = r[i] + beta * p[i];
		}
	}
}

void Steepest_Descent(std::vector<std::vector<double>>& A, std::vector<double>& x, std::vector<double>& b)
{
	int n = (int)x.size();
	std::vector<double> Ax = MatrixMulVector(A, x);
	std::vector<double> r = VectorAdd(b, Ax, 1);
	while (1)
	{
		if (VectorLen(r) < 1e-3) break;
		double rTr = Vector_aTa(r);
		double a = rTr / Vector_aTMa(r, A);
		for (int i = 0; i < n; ++i)
		{
			x[i] = x[i] + a * r[i];
		}
		r = VectorAdd(b, Ax, 1);
	}
}

void Linear_solution_SOR(std::vector<std::vector<double>>& A, std::vector<double>& x, std::vector<double>& b, double w)
{
	int n = (int)x.size();
	while (1)
	{
		for (int i = 0; i < n; ++i)
		{
			x[i] = (1 - w) * x[i] + w / A[i][i] * (b[i]);
			for (int j = 0; j <= i - 1; ++j)
				x[i] -= w / A[i][i] * A[i][j] * x[j];
			for (int j = i+1; j < n; ++j)
				x[i] -= w / A[i][i] * A[i][j] * x[j];
		}
		std::vector<double> Ax = MatrixMulVector(A, x);
		std::vector<double> r = VectorAdd(b, Ax, 1);
		if (VectorLen(r) < 1e-3) break;
	}
}