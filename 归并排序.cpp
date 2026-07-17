#include "headers/basic.h"
const int N = 10;
void MergeSort(int a[], int l, int r) {
	if (l >= r) return;
	int mid = (l + r) >> 1;
	MergeSort(a, l, mid);
	MergeSort(a, mid + 1, r);
	int i = l, j = mid + 1, k = l, tmp[N];
	while (i <= mid && j <= r)
		if (a[i] <= a[j]) tmp[k++] = a[i++];
		else tmp[k++] = a[j++];
	while (i <= mid)
		tmp[k++] = a[i++];
	while (j <= r)
		tmp[k++] = a[j++];
	rep(i, l, r) a[i] = tmp[i];
}
