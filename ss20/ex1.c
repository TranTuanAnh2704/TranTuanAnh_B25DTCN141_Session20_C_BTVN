#include <stdio.h>

	struct sinhVien{
		char name[50];
		int age;
		char phoneNumber[12];
	};
int main(){
	struct sinhVien sv = {
		"TRAN TUAN ANH",
		18,
		"0333374472"
		
	};
	
	printf("Ten sinh vien: %s",sv.name);
	printf("\nTuoi sinh vien: %d",sv.age);
	printf("\nSo dien thoai sinh vien: %s",sv.phoneNumber);
	
	
	return 0;
}

