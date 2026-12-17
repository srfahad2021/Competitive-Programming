const int N = 2010; const int mx_size = 60;
vector<int> gr(N, -1);
void cal_grundy(){
	gr[0] = gr[1] = gr[2] = 0;
	for (int i = 3; i < N; i++){
		vector<int> all_gr(mx_size, 0);
		for (int j = 1; j < (i + 1) / 2; j++){all_gr[(gr[j] ^ gr[i - j])] = 1;}
		for (int j = 0; j < mx_size; j++){
			if (all_gr[j] == 0){ gr[i] = j; break;}
		}
	}
}
