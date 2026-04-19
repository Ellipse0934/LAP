// matrix.hpp
// Define basic classes (ugh!)
// Perhaps unnecessary now but eventually there should be the question
// of different matrix types and how to compose their operations with
// specializations. I'm not sure what I'm talking about but things should get
// clear with time. 
#include <iostream>
#include <vector>
#include <algorithm>

typedef std::pair<size_t, size_t> MatrixDims;
typedef unsigned long ul;

template <typename T>
class AbstractMatrix{
    public:
    virtual MatrixDims dims() const {
		throw "err";
	};
	virtual bool inbounds(size_t row, size_t col) {
		auto idx = col * dims().first + row;
		return ((idx >= 0) && (idx < dims().first * dims().second));
	}
    virtual T getindex(size_t i, size_t j) const {
		throw "err";
	}
	virtual T operator[](int i, int j) const {
		return getindex(i, j);
	}
    virtual void setindex(size_t i, size_t j) {
		throw "err";
	};
	AbstractMatrix<T>(){};
};

// Row or column major
enum class MatrixOrdering {
    Row,
    Column,
    CSC
};

template <typename T>
class Matrix: public AbstractMatrix<T> {
        const MatrixDims dims_;
        const std::unique_ptr<T> data;
        const MatrixOrdering ord;
    public:
        Matrix(int i, int j):
            dims_(std::make_pair(i, j)),
            data(new T[i * j]),
            ord(){}
	MatrixDims dims() const {
		return dims_;
	}
	Matrix(const Matrix<T> &A):
	    dims_(A.dims()),
	    data(new T[A.dims().first * A.dims().second]),
	    ord() {
		    for(auto r = 0; r < A.dims().first; r += 1){
			for(auto c = 0; c < A.dims().second; c += 1){
				(*this).setindex(r, c, A[r, c]);
			}
		    }
	}
	void setindex(size_t row, size_t col, T val) {
		auto idx = dims_.first * col + row;
		if((idx < dims_.first * dims_.second) &&
			idx >= 0){
			data.get()[idx] = val;
		}
	}
	T getindex(size_t row, size_t col) const {
		auto idx = dims_.first * col + row;
		if((idx < dims_.first * dims_.second) &&
			idx >= 0){
			return data.get()[idx];
		}
		throw std::out_of_range("OOB");
	}
	T operator[](int i, int j) const {
		return getindex(i, j);
	}
	Matrix operator*(const AbstractMatrix<T>& rhs){
		const auto &m = rhs;
		auto d0 = (*this).dims();
		auto d1 = m.dims();

        std::cout << d0.first << ' ' << d0.second << '\n';
        std::cout << d1.first << ' ' << d1.second << '\n';
		if (d0.second != d1.first) {
            std::cout << "Invalid" << '\n';
			throw std::invalid_argument("Matrix dimensions must be compatible for multiplication");
		}
		Matrix<T> res(d0.first, d1.second);
		for(auto r = 0; r < d0.first; r += 1){
			for(auto c = 0; c < d1.second; c += 1) {
				auto val = T(0);
				for(auto x = 0; x < d0.second; x += 1) {
					val += (*this)[r, x] * m[x, c];
				}
				res.setindex(r, c, val);
			}
		}
		return res;
	}
	void print() {
		std::cout << "[ ";
		for(auto r = 0; r < std::min(dims_.first, ul(6)); r += 1){
			for(auto c = 0; c < std::min(dims_.second, ul(6)); c += 1){
				std::cout << (*this)[r, c] << ", ";
			};
			std::cout << "\n  ";
		};
		std::cout << "];" << std::endl;
	}
};

template <typename T>
class IdentityMatrix: public AbstractMatrix<T> {
        size_t N;
    public:
        IdentityMatrix(int n): N(n){};
	MatrixDims dims() const {
		return std::make_pair(N, N);
	}
	T getindex(size_t i, size_t j) const {
		// TODO: -0.f neutral element 
		return i == j ? T(1) : T(0);
	}
	T operator[](int i, int j) const {
		return getindex(i, j);
	}
};

template <typename T>
class DiagonalMatrix{
        size_t N;
	const std::unique_ptr<T> data;
    public:
        DiagonalMatrix(std::vector<T> v): N(v.size()),
		data(new T[v.size()]){
			std::copy(v.begin(), v.end(), data.get());
		};
	MatrixDims dims() const {
		return std::make_pair(N, N);
	}
	T getindex(size_t i, size_t j) {
		// TODO: -0.f neutral element 
		return i == j ? T(0) : data.get()[i];
	}
};
template <typename T>
class OnesMatrix{
        size_t N;
    public:
        OnesMatrix(int n): N(n){};
	MatrixDims dims() const {
		return std::make_pair(N, N);
	}
	T getindex(size_t i, size_t j) {
		
	}
};

template <typename T>
class ZeroesMatrix{
        size_t N;
    public:
        ZeroesMatrix(int n): N(n){};
	MatrixDims dims() const {
		return std::make_pair(N, N);
	}
	T getindex(size_t i, size_t j) {
		// TODO: -0.f neutral element
		return T(0);
	}
};


/* RandomMatrix<T>(m, n)
 *
 * Generate an m cross n matrix with values between 0 and 1
 *
template <typename T>
class RandomMatrix<T>{

};*/
/*
int main(){
	auto m = IdentityMatrix<float>(5);
	std::cout << m.getindex(0, 0) << '\n';


	auto m2 = Matrix<float>(5, 5);
	for(int i = 0; i < m2.dims().second; i++){
	for(int j = 0; j < m2.dims().first; j++){
		m2.setindex(j, i, rand());
	}
	}
	m2.print();

    try{
	auto m3 = m2 * (m);
    m3.print();
    }
    catch(std::exception e){
        std::cout << e.what() << '\n';
    }

}*/
