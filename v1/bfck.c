#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
enum commands{INC_PTR, DEC_PTR, INC_VAL, DEC_VAL, CMD_OUT, CMD_IN, LOOP_STRT, LOOP_END};
struct command_ent {
	enum commands cmd;
	size_t line;
	size_t cl;
};
struct cmd_ls {
	struct command_ent *itms;
	size_t cnt;
	size_t cpcty;
};
void cmd_ls_innit(struct cmd_ls *ls) {
	if(ls) {
		ls->itms = NULL;
		ls->cnt = 0;
		ls->cpcty = 0;
	}
}
void cmd_fri_ls(struct cmd_ls *ls) {
	if(ls) {
		free(ls->itms);
		ls->itms = NULL;
		ls->cnt = 0;
		ls->cpcty = 0;
	}
}
int push(struct cmd_ls *ls , struct command_ent *ent) {
	size_t harder_cap;
	if(!ls || !ent) {
		return -1;
	}
	if(ls->cnt == ls->cpcty) {
		if(ls->cpcty == 0) {
			harder_cap = 64;
		}
		else {
			harder_cap = ls->cpcty * 2;
		}
		struct command_ent *temp = realloc(ls->itms , harder_cap *sizeof(*ls->itms));
			if(temp == NULL) {
				return -1;
			}
			else {
				ls->itms = temp;
				ls->cpcty = harder_cap;
			}
	}
	ls->itms[ls->cnt] = *ent;
	ls->cnt++;
	return 0;
}
char * load_file(const char *pth) {
	if(!pth) {
		return NULL;
	}
	FILE *opn = fopen(pth , "rb");
	if(!opn) {
		return NULL;
	}
	fseek(opn , 0, SEEK_END);
	long ofst = ftell(opn);
	if(ofst < 0) {
		fclose(opn);
		return NULL;
	}
	fseek(opn , 0 , SEEK_SET);
	size_t len = (size_t)ofst;
	char *buf = malloc(len + 1);
	if(!buf) {
		fclose(opn);
		return NULL;
	}
	fread(buf , 1 , len , opn);
	buf[len] = '\0';
	fclose(opn);
	return buf;
}
int scan_loop(const char *sus , struct cmd_ls *ls) {
	if(sus == NULL || ls == NULL) {
		return -1;
	}
	size_t lne = 1;
	size_t cln = 1;
	for(size_t i = 0; sus[i] != '\0'; i++) {
	int u;
	struct command_ent et;	
	switch(sus[i]) {
			case '>':
				et.cmd = INC_PTR;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			case '<':
				et.cmd = DEC_PTR;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			case '+':
				et.cmd = INC_VAL;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			case '-':
				et.cmd = DEC_VAL;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			case '.':
				et.cmd = CMD_OUT;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			case ',':
				et.cmd = CMD_IN;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			case '[':
				et.cmd = LOOP_STRT;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			case ']':
				et.cmd = LOOP_END;
				et.line = lne;
				et.cl = cln;
				u = push(ls , &et);
				if(u < 0) {
					return -1;
				}
				break;
			}
		if(sus[i] == '\n') {
			lne++;
			cln = 1;
		}
		else {
			cln++;
		}
	}
	return 0;
}
int execute(const struct cmd_ls *ls) {
	if(ls == NULL || (ls->cnt == 0 && !ls->itms)) {
		printf("error.\n");
		return -1;
	}
	unsigned char *opj = calloc(30000 , sizeof(unsigned char));
	if(opj == NULL) {
		printf("memalloc error.\n");
		return -1;
	}
	size_t indx = 0;
	size_t redx = 0;
	while(redx < ls->cnt) {
		switch(ls->itms[redx].cmd) {
			case INC_PTR:
				if(indx + 1 >= 30000) {
					printf("overflow.\n");
					free(opj);
					return -1;
				}
				indx++;
				break;
			case DEC_PTR:
				if(indx == 0) {
					printf("index is 0.\n");
					free(opj);
					return -1;
				}
				indx--;
				break;
			case INC_VAL:
				opj[indx]++;
				break;
			case DEC_VAL:
				opj[indx]--;
				break;
			case CMD_OUT:
				putchar(opj[indx]);
				break;
			case CMD_IN: 
				{
				int otpt = getchar();
				if(otpt < 0 || otpt == EOF) {
					opj[indx] = 0;
					break;
				}
				opj[indx] = (unsigned char)otpt;
				break; 
			}
			case LOOP_STRT: 
				{
				if(opj[indx] != 0) {
					break;
				}
				else if(opj[indx] == 0) {
					size_t scn = redx + 1;
					size_t dpth = 1;
					while(scn < ls->cnt && dpth > 0) {
						if(ls->itms[scn].cmd == LOOP_STRT) {
							dpth++;
						}
						else if(ls->itms[scn].cmd == LOOP_END) {
							dpth--;
						}
						scn++;
					}
						if(dpth > 0) {
							printf("'[' loop with no ']' , check thoroughly for errors.\n");
							free(opj);
							return -1;
						}
						else if(dpth == 0) {
							redx = scn;
							continue;
						}
					}
				}
			case LOOP_END:
				{
				if(opj[indx] == 0) {
					break;
				}
				else if(opj[indx] != 0) {
					if(redx == 0) {
						printf("']' with no '[', check thoroughly.\n");
						free(opj);
						return -1;
					}
					size_t scn = redx - 1;
					size_t dpth = 1;
					while(dpth > 0) {
						if(ls->itms[scn].cmd == LOOP_END) {
							dpth++;
						}
						else if(ls->itms[scn].cmd == LOOP_STRT) {
							dpth--;
						}
						if(dpth == 0) {
							break;
						}
						if(scn == 0) {
							break;
						}
						scn--;
					}
					if(dpth > 0) {
						printf("no '[' with ']'. check again for mistakes.\n");
						free(opj);
						return -1;
					}
					redx = scn;
					continue;
				}
			}
		}
	redx++;
	}
	free(opj);
	return 0;
}
int main(int argc , char **argv) {
	if(argc == 2) {
		struct cmd_ls glo;
		cmd_ls_innit(&glo);
		char *simg = load_file(argv[1]);
		if(simg == NULL) {
			printf("no file found.\n");
			cmd_fri_ls(&glo);
			return 1;
		}
		int gt = scan_loop(simg , &glo);
		if(gt < 0) {
			printf("unable to find charecters.\n");
			free(simg);
			cmd_fri_ls(&glo);
			return 1;
		}
		printf("commands scanned: %zu\n" , glo.cnt);
		int exs = execute(&glo);
		if(exs < 0) {
			printf("unable to execute file.\n");
			free(simg);
			cmd_fri_ls(&glo);
			return -1;
		}
		free(simg);
		cmd_fri_ls(&glo);
		return 0;
	}
	else {
		fprintf(stderr , "usage: %s <your-bf-file>\n" , argv[0]);
		return 1;
	}
}
