// The SGI STL algorithms of the PS2's gcc 2.95 library (stl_algo.h / stl_heap.h / stl_algobase.h), written once
// as templates for the PC build's STL instances (pc/stl/stl_instances.cpp). Same steps, same comparison order,
// same element moves as the PS2 instances, so sorts of equal keys and heap orders come out identical.
// `comp(a, b)` / `pred(x)` take lvalues (the game's functors take non-const references).
#pragma once
#include <cstddef>
#include <utility>

namespace sgi {

// ---- heap (stl_heap.h) --------------------------------------------------------------------------------
template <class It, class T, class Comp> void push_heap(It first, int holeIndex, int topIndex, T value, Comp comp) {
	int parent = (holeIndex - 1) / 2;
	while (holeIndex > topIndex && comp(first[parent], value)) {
		first[holeIndex] = first[parent];
		holeIndex = parent;
		parent = (holeIndex - 1) / 2;
	}
	first[holeIndex] = value;
}

template <class It, class T, class Comp> void adjust_heap(It first, int holeIndex, int len, T value, Comp comp) {
	int topIndex = holeIndex;
	int secondChild = 2 * holeIndex + 2;
	while (secondChild < len) {
		if (comp(first[secondChild], first[secondChild - 1])) secondChild--;
		first[holeIndex] = first[secondChild];
		holeIndex = secondChild;
		secondChild = 2 * (secondChild + 1);
	}
	if (secondChild == len) {
		first[holeIndex] = first[secondChild - 1];
		holeIndex = secondChild - 1;
	}
	push_heap(first, holeIndex, topIndex, value, comp);
}

template <class It, class Comp> void make_heap(It first, It last, Comp comp) {
	int len = (int)(last - first);
	if (len < 2) return;
	int parent = (len - 2) / 2;
	while (true) {
		auto v = first[parent];
		adjust_heap(first, parent, len, v, comp);
		if (parent == 0) return;
		parent--;
	}
}

template <class It, class T, class Comp> void pop_heap(It first, It last, It result, T value, Comp comp) {
	*result = *first;
	adjust_heap(first, 0, (int)(last - first), value, comp);
}

template <class It, class Comp> void sort_heap(It first, It last, Comp comp) {
	while (last - first > 1) {
		auto v = *(last - 1);
		pop_heap(first, last - 1, last - 1, v, comp);
		--last;
	}
}

// ---- sort (stl_algo.h) --------------------------------------------------------------------------------
constexpr int kThreshold = 16;   // __stl_threshold

template <class It, class Comp> void partial_sort(It first, It middle, It last, Comp comp) {
	make_heap(first, middle, comp);
	for (It i = middle; i < last; ++i)
		if (comp(*i, *first)) {
			auto v = *i;
			pop_heap(first, middle, i, v, comp);
		}
	sort_heap(first, middle, comp);
}

// __median(a, b, c, comp): returns which of the three to copy as the pivot
template <class T, class Comp> T &median(T &a, T &b, T &c, Comp comp) {
	if (comp(a, b)) {
		if (comp(b, c)) return b;
		if (comp(a, c)) return c;
		return a;
	}
	if (comp(a, c)) return a;
	if (comp(b, c)) return c;
	return b;
}

template <class It, class T, class Comp> It unguarded_partition(It first, It last, T &pivot, Comp comp) {
	while (true) {
		while (comp(*first, pivot)) ++first;
		--last;
		while (comp(pivot, *last)) --last;
		if (!(first < last)) return first;
		std::swap(*first, *last);
		++first;
	}
}

template <class It, class Comp> void introsort_loop(It first, It last, int depth_limit, Comp comp) {
	while (last - first > kThreshold) {
		if (depth_limit == 0) {
			partial_sort(first, last, last, comp);
			return;
		}
		--depth_limit;
		auto pivot = median(*first, *(first + (last - first) / 2), *(last - 1), comp);
		It cut = unguarded_partition(first, last, pivot, comp);
		introsort_loop(cut, last, depth_limit, comp);
		last = cut;
	}
}

template <class It, class T, class Comp> void unguarded_linear_insert(It last, T val, Comp comp) {
	It next = last;
	--next;
	while (comp(val, *next)) {
		*last = *next;
		last = next;
		--next;
	}
	*last = val;
}

template <class It, class Comp> void linear_insert(It first, It last, Comp comp) {
	auto val = *last;
	if (comp(val, *first)) {
		for (It p = last; p != first; --p) *p = *(p - 1);   // copy_backward(first, last, last + 1)
		*first = val;
	} else {
		unguarded_linear_insert(last, val, comp);
	}
}

template <class It, class Comp> void insertion_sort(It first, It last, Comp comp) {
	if (first == last) return;
	for (It i = first + 1; i != last; ++i) linear_insert(first, i, comp);
}

template <class It, class Comp> void final_insertion_sort(It first, It last, Comp comp) {
	if (last - first > kThreshold) {
		insertion_sort(first, first + kThreshold, comp);
		for (It i = first + kThreshold; i != last; ++i) {
			auto v = *i;
			unguarded_linear_insert(i, v, comp);
		}
	} else {
		insertion_sort(first, last, comp);
	}
}

// ---- searching: `less(elem)` is comp(*middle, val), `greater(elem)` is comp(val, *middle) ----------------
template <class It, class Adv, class Less> It lower_bound(It first, int len, Adv advance, Less less) {
	while (len > 0) {
		int half = len >> 1;
		It middle = advance(first, half);
		if (less(middle)) {
			first = advance(middle, 1);
			len = len - half - 1;
		} else {
			len = half;
		}
	}
	return first;
}

template <class It, class Adv, class Greater> It upper_bound(It first, int len, Adv advance, Greater greater) {
	while (len > 0) {
		int half = len >> 1;
		It middle = advance(first, half);
		if (greater(middle)) {
			len = half;
		} else {
			first = advance(middle, 1);
			len = len - half - 1;
		}
	}
	return first;
}

// partition for bidirectional iterators (pointers here)
template <class T, class Pred> T *partition(T *first, T *last, Pred pred) {
	while (true) {
		while (true) {
			if (first == last) return first;
			if (pred(*first)) ++first;
			else break;
		}
		--last;
		while (true) {
			if (first == last) return first;
			if (!pred(*last)) --last;
			else break;
		}
		std::swap(*first, *last);
		++first;
	}
}

template <class T, class Pred> T *find_if(T *first, T *last, Pred pred) {
	while (first != last && !pred(*first)) ++first;
	return first;
}

template <class T, class Pred> T *remove_if(T *first, T *last, Pred pred) {
	first = find_if(first, last, pred);
	if (first == last) return first;
	T *result = first;
	for (T *p = first + 1; p != last; ++p)    // remove_copy_if(++next, last, first, pred)
		if (!pred(*p)) {
			*result = *p;
			++result;
		}
	return result;
}

}  // namespace sgi
