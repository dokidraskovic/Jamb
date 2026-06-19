#include <stdio.h>
#include <stdlib.h>
#include <Windows.h>

const int aR = 429493445;  //KONSTANTE SU
const int cR = 907633385;   //UZETE SA 
const long long mR = 4294967296; //PREZENTACIJE VEZBI
unsigned long randV;

typedef struct matrica
{
	int* c, * v, * r;
	int n;

}Matrica;

Matrica* kreiraj_matricu()
{
	Matrica* m = malloc(1 * sizeof(Matrica));
	m->c = calloc(4, sizeof(int));
	m->v = malloc(sizeof(int));
	m->r = malloc(sizeof(int));
	m->n = 3;
	return m;

}

//i-kolona,j-vrsta

void dodaj_element(Matrica* mat, int i, int j, int vr)
{
	if ((i > 2) || (j > 10))
	{
		printf("Nedozvoljena vrednost za kolonu ili red\n");
		return;
	}
	if (mat->c[3] == 0)
	{
		mat->r = realloc(mat->r, (mat->c[3] + 2) * sizeof(int));
		mat->v = realloc(mat->v, (mat->c[3] + 2) * sizeof(int));
		for (int k = i + 1; k <= mat->n; k++)
		{
			mat->c[k] += 2;
		}
		mat->r[0] = j;
		if (vr == 0)
			mat->v[0] = -1;
		else
			mat->v[0] = vr;
		mat->r[1] = 10;
		mat->v[1] = vr;
		return;

	}
	int brojac = 0;
	while (mat->c[i] + brojac < mat->c[i + 1])
	{
		if (mat->r[mat->c[i] + brojac] > j)
		{
			break;
		}
		brojac++;
	}
	if (mat->c[i] == mat->c[i + 1])
	{
		mat->r = realloc(mat->r, (mat->c[3] + 2) * sizeof(int));
		mat->v = realloc(mat->v, (mat->c[3] + 2) * sizeof(int));
		for (int k = 0; k < 2; k++)
		{
			while (mat->c[i] + brojac + k <= mat->c[3] + k)
			{
				mat->r[mat->c[3] + k] = mat->r[mat->c[i] + brojac + k];
				mat->r[mat->c[i] + brojac + k] = j;
				j = mat->r[mat->c[3] + k];
				mat->v[mat->c[3] + k] = mat->v[mat->c[i] + brojac + k];
				if (vr == 0 && mat->r[mat->c[i] + brojac + k] != 10)
					mat->v[mat->c[i] + brojac + k] = -1;
				else
					mat->v[mat->c[i] + brojac + k] = vr;
				vr = mat->v[mat->c[3] + k];
				brojac++;
			}
			j = 10;
			brojac = 0;
			vr = mat->v[mat->c[i]];
			if (vr == -1)
				vr = 0;
		}
		do
		{
			mat->c[++i] += 2;
		} while (i < 4);

	}
	else
	{
		mat->r = realloc(mat->r, (mat->c[3] + 1) * sizeof(int));
		mat->v = realloc(mat->v, (mat->c[3] + 1) * sizeof(int));
		int pomocna_vrednost = vr;
		while (mat->c[i] + brojac <= mat->c[3])
		{
			mat->r[mat->c[3]] = mat->r[mat->c[i] + brojac];
			mat->r[mat->c[i] + brojac] = j;
			j = mat->r[mat->c[3]];
			mat->v[mat->c[3]] = mat->v[mat->c[i] + brojac];
			if (vr == 0 && mat->r[mat->c[i] + brojac] != 10)
			{
				mat->v[mat->c[i] + brojac] = -1;
			}
			else
				mat->v[mat->c[i] + brojac] = vr;
			vr = mat->v[mat->c[3]];
			brojac++;
		}
		vr = pomocna_vrednost;
		int pom = i;
		do
		{
			mat->c[++pom]++;
		} while (pom < 4);
		mat->v[mat->c[i + 1] - 1] += vr;
	}

}

void pretvaranje_matrice(int*** matrica, Matrica* mat)
{

	(*matrica) = malloc(11 * sizeof(int*));
	for (int i = 0; i < 11; i++)
	{
		(*matrica)[i] = calloc(mat->n, sizeof(int));
	}
	int br = 0;
	while (br < mat->n)
	{
		int brojac = 0;
		while (mat->c[br] + brojac < mat->c[br + 1])
		{
			(*matrica)[mat->r[mat->c[br] + brojac]][br] = mat->v[mat->c[br] + brojac];
			brojac++;
		}
		br++;
	}
}
//i - kolona, j - vrsta
void dodavanje_obicna_matrica(int** matrica, int i, int j, int vr)
{
	if (vr == 0)
		matrica[j][i] = -1;
	else
		matrica[j][i] = vr;
	matrica[10][i] += vr;
}
void ispis_matrice(Matrica* mat, int** matrica)
{
	int* niz = calloc(3, sizeof(int));
	printf("    JAMB        NA DOLE    NA GORE    RUCNA    \n");

	for (int i = 0; i < 12; i++)
	{
		switch (i)
		{
		case 0:
		{
			printf("     1        ");
			break;
		}
		case 1:
		{
			printf("     2        ");
			break;
		}
		case 2:
		{
			printf("     3        ");
			break;
		}
		case 3:
		{
			printf("     4        ");
			break;
		}
		case 4:
		{
			printf("     5        ");
			break;
		}
		case 5:
		{
			printf("     6        ");
			break;
		}
		case 6:
		{
			printf("     S        ");
			break;
		}
		case 7:
		{
			printf("Kenta 66 56 46");
			break;
		}
		case 8:
		{
			printf("    Ful 30    ");
			break;
		}
		case 9:
		{
			printf("   Poker 40   ");
			break;
		}
		case 10:
		{
			printf("   Jamb 50    ");
			break;
		}
		case 11:
		{

			printf("     S        ");
			break;
		}



		}
		if (i == 6)
		{
			for (int j = 0; j < 3; j++)
			{
				printf("      %d   ", niz[j]);
			}
			free(niz);
			printf("\n");
			continue;
		}
		int pom = i;
		if (i > 6)
		{
			i--;
		}
		if (matrica == NULL)
		{
			int j = 0;
			while (j < 3)
			{
				int brojac = 0;
				while ((mat->c[j] + brojac) < mat->c[j + 1])
				{
					if (mat->r[mat->c[j] + brojac] > i)
					{
						printf("          ");
						break;
					}
					if (mat->r[mat->c[j] + brojac] == i)
					{
						if (mat->v[mat->c[j] + brojac] != -1)
						{
							printf("      %d   ", mat->v[mat->c[j] + brojac]);
							niz[j] += mat->v[mat->c[j] + brojac];
						}
						else
						{
							printf("      X   ");
						}
						break;
					}
					brojac++;
				}
				if ((mat->c[j + 1] - mat->c[j]) == 0)
				{
					printf("         ");
				}
				j++;
			}
		}
		else
		{
			int j = 0;
			while (j < 3)
			{
				if (matrica[i][j] != -1)
				{
					printf("      %d   ", matrica[i][j]);
					niz[j] += matrica[i][j];
				}
				else
				{
					printf("      X   ");
				}
				j++;
			}
		}
		i = pom;
		printf("\n");
	}

}

int generisanje_random(unsigned long* rand, const int aR, const int cR, const long long mR)
{
	(*rand) = aR * (*rand) + cR;  //FORMULA JE UZETA SA PREZENTACIJE VEZBI
	return (1 + ((int)(1.0 * (*rand) / mR * 100) % 6));
}

void bacanje_kockice(int* kockice, short* k, int brK)
{
	for (int i = 0; i < brK; i++)
	{
		kockice[k[i]] = generisanje_random(&randV, aR, cR, mR);
	}
}

int potez_bacanja_kockica(int* kockice, int rb_potez, Matrica* mat, int** matrica)
{
	int moze_na_gore = 0;
	int moze_na_dole = 0;
	int moze_rucna = 0;;
	int moze_bacanje = 0;
	printf("Da li hocete da upisete vrednost u polje");
	if (matrica == NULL)
	{
		if (mat->c[0] == mat->c[1] || mat->r[mat->c[1] - 2] != 9)
		{
			printf(" '1.Na dole,");
			moze_na_dole = 1;
		}
		if (mat->c[1] == mat->c[2] || mat->r[mat->c[1]] != 0)
		{
			printf(" '2.Na gore,");
			moze_na_gore = 1;
		}
	}
	else
	{
		if (matrica[9][0] == 0)
		{
			printf(" '1.Na dole,");
			moze_na_dole = 1;
		}
		if (matrica[0][1] == 0)
		{
			printf(" '2.Na gore,");
			moze_na_gore = 1;
		}
	}
	if (rb_potez == 0)
	{
		if (matrica == NULL)
		{
			if (mat->c[3] - mat->c[2] != 11)
			{
				moze_rucna = 1;
				printf(" '3.Rucna'");
			}
		}
		else
		{
			for (int i = 0; i < 10; i++)
			{
				if (matrica[i][2] == 0)
				{
					moze_rucna = 1;
					printf(" '3.Rucna'");
					break;
				}
			}
		}
	}
	if (!moze_na_dole && !moze_na_gore && !moze_rucna)
		return -1;
	if (rb_potez < 2)
	{
		printf(" ili da bacite kockice ponovo (4)");
		moze_bacanje = 1;
	}
	printf("\n");
	int opcija;
	scanf("%d", &opcija);
	while ((moze_rucna == 0 && opcija == 3) || (moze_bacanje == 0 && opcija == 4) || (opcija == 1 && moze_na_dole == 0) || (opcija == 2 && moze_na_gore == 0) || opcija < 0 || opcija > 4)
	{
		printf("Neispravna opcija, izaberite opciju ponovo\n");
		scanf("%d", &opcija);
	}
	int s = 0;
	int red;
	if (opcija == 1)
	{
		if (matrica == NULL)
		{
			if (mat->c[1] == mat->c[0])
			{
				for (int i = 0; i < 5; i++)
				{
					if (kockice[i] == 1)
					{
						s += 1;
					}
				}
				dodaj_element(mat, 0, 0, s);
				return 1;
			}
		}
		else
		{
			if (matrica[0][0] == 0)
			{
				for (int i = 0; i < 5; i++)
				{
					if (kockice[i] == 1)
					{
						s += 1;
					}
				}
				dodavanje_obicna_matrica(matrica, 0, 0, s);
				return 1;
			}
		}
		if (matrica == NULL)
		{
			red = mat->r[mat->c[1] - 2] + 1;
		}
		else
		{
			for (int i = 0; i < 10; i++)
			{
				if (matrica[i][0] == 0)
				{
					red = i;
					break;
				}
			}
		}
		if (red < 6)
		{
			for (int i = 0; i < 5; i++)
			{
				if (kockice[i] == red + 1)
				{
					s += red + 1;
				}
			}
			if (matrica == NULL)
				dodaj_element(mat, 0, red, s);
			else
				dodavanje_obicna_matrica(matrica, 0, red, s);
		}
		else if (red == 6)
		{
			s = 66 - 10 * rb_potez;
			int pom_niz[6] = { 0,0,0,0,0,0 };
			for (int i = 0; i < 5; i++)
			{
				if (pom_niz[kockice[i] - 1] == 1)
				{
					s = 0;
					break;
				}
				pom_niz[kockice[i] - 1]++;
			}
			if (matrica == NULL)
				dodaj_element(mat, 0, 6, s);
			else
				dodavanje_obicna_matrica(matrica, 0, 6, s);
		}
		else if (red == 7)
		{
			int par1 = -1, par2 = -1;
			int pom_niz[6] = { 0,0,0,0,0,0 };
			for (int i = 0; i < 5; i++)
			{
				if (pom_niz[kockice[i] - 1] == 1)
				{
					par1 = kockice[i];
				}
				else if (pom_niz[kockice[i] - 1] == 2)
				{
					par2 = kockice[i];
				}
				pom_niz[kockice[i] - 1]++;
			}
			if (par1 != -1 && par2 != -1 && par1 != par2)
			{
				s = 3 * par2 + 2 * par1 + 30;
			}
			if (matrica == NULL)
				dodaj_element(mat, 0, 7, s);
			else
				dodavanje_obicna_matrica(matrica, 0, 7, s);
		}
		else if (red == 8)
		{
			int prvi, drugi = -1;
			prvi = kockice[0];
			int broj_prvi = 1;
			int broj_drugi;
			for (int i = 1; i < 5; i++)
			{
				if (prvi != kockice[i])
					if (drugi == -1)
					{
						drugi = kockice[i];
						broj_drugi = 1;
					}
					else if (drugi != kockice[i])
					{
						break;
					}
					else
					{
						broj_drugi++;
					}
				else
				{
					broj_prvi++;
				}

			}
			int glavni;
			if (broj_prvi > broj_drugi)
				glavni = prvi;
			else glavni = drugi;
			if (broj_drugi >= 4 || broj_prvi >= 4)
				s = glavni * 4 + 40;
			else
				s = 0;
			if (matrica == NULL)
				dodaj_element(mat, 0, red, s);
			else
				dodavanje_obicna_matrica(matrica, 0, red, s);
		}
		else if (red == 9)
		{
			s = kockice[0];
			if (kockice[2] != kockice[0])
			{
				s = 0;
			}
			else
			{
				for (int i = 0; i < 2; i++)
				{
					if (kockice[i] != kockice[4 - i])
					{
						s = 0;
						break;
					}
				}
			}
			if (s != 0)
				s = s * 5 + 50;
			else
				s = 0;
			if (matrica == NULL)
				dodaj_element(mat, 0, red, s);
			else
				dodavanje_obicna_matrica(matrica, 0, red, s);
		}
	}
	else if (opcija == 2)
	{
		if (matrica == NULL)
		{
			if (mat->c[2] == mat->c[1])
			{
				s = kockice[0];
				if (kockice[2] != kockice[0])
				{
					s = 0;
				}
				else
				{
					for (int i = 0; i < 2; i++)
					{
						if (kockice[i] != kockice[4 - i])
						{
							s = 0;
							break;
						}
					}
				}
				if (s != 0)
					s = s * 5 + 50;
				else
					s = 0;
				dodaj_element(mat, 1, 9, s);
				return 1;
			}
		}
		else
		{
			if (matrica[9][1] == 0)
			{
				s = kockice[0];
				if (kockice[2] != kockice[0])
				{
					s = 0;
				}
				else
				{
					for (int i = 0; i < 2; i++)
					{
						if (kockice[i] != kockice[4 - i])
						{
							s = 0;
							break;
						}
					}
				}
				if (s != 0)
					s = s * 5 + 50;
				else
					s = 0;
				dodavanje_obicna_matrica(matrica, 1, 9, s);
				return 1;
			}
		}
		if (matrica == NULL)
		{
			red = mat->r[mat->c[1]] - 1;
		}
		else
		{
			for (int i = 9; i >= 0; i--)
			{
				if (matrica[i][1] == 0)
				{
					red = i;
					break;
				}
			}
		}
		if (red < 6)
		{
			for (int i = 0; i < 5; i++)
			{
				if (kockice[i] == red + 1)
				{
					s += red + 1;
				}
			}
			if (matrica == NULL)
				dodaj_element(mat, 1, red, s);
			else
				dodavanje_obicna_matrica(matrica, 1, red, s);
		}
		else if (red == 6)
		{
			s = 66 - 10 * rb_potez;
			int pom_niz[6] = { 0,0,0,0,0,0 };
			for (int i = 0; i < 5; i++)
			{
				if (pom_niz[kockice[i] - 1] == 1)
				{
					s = 0;
					break;
				}
				pom_niz[kockice[i] - 1]++;
			}
			if (matrica == NULL)
				dodaj_element(mat, 1, 6, s);
			else
				dodavanje_obicna_matrica(matrica, 1, 6, s);
		}
		else if (red == 7)
		{
			int par1 = -1, par2 = -1;
			int pom_niz[6] = { 0,0,0,0,0,0 };
			for (int i = 0; i < 5; i++)
			{
				if (pom_niz[kockice[i] - 1] == 1)
				{
					par1 = kockice[i];
				}
				else if (pom_niz[kockice[i] - 1] == 2)
				{
					par2 = kockice[i];
				}
				pom_niz[kockice[i] - 1]++;
			}
			if (par1 != -1 && par2 != -1 && par1 != par2)
			{
				s = 3 * par2 + 2 * par1 + 30;
			}
			if (matrica == NULL)
				dodaj_element(mat, 1, 7, s);
			else
				dodavanje_obicna_matrica(matrica, 1, 7, s);
		}
		else if (red == 8)
		{
			int prvi, drugi = -1;
			prvi = kockice[0];
			int broj_prvi = 1;
			int broj_drugi;
			for (int i = 1; i < 5; i++)
			{
				if (prvi != kockice[i])
					if (drugi == -1)
					{
						drugi = kockice[i];
						broj_drugi = 1;
					}
					else if (drugi != kockice[i])
					{
						break;
					}
					else
					{
						broj_drugi++;
					}
				else
				{
					broj_prvi++;
				}

			}
			int glavni;
			if (broj_prvi > broj_drugi)
				glavni = prvi;
			else glavni = drugi;
			if (broj_drugi >= 4 || broj_prvi >= 4)
				s = glavni * 4 + 40;
			else
				s = 0;
			if (matrica == NULL)
				dodaj_element(mat, 1, red, s);
			else
				dodavanje_obicna_matrica(matrica, 1, red, s);
		}
	}
	else if (opcija == 3)
	{
		if (matrica == NULL)
		{
			int postoji = 1;
			while (postoji)
			{
				printf("Unesite red u koji zelite da upisete vrednost sa kockica\n");
				scanf("%d", &red);
				postoji = 0;
				for (int i = mat->c[2]; i < mat->c[3]; i++)
				{
					if (mat->r[i] == red)
					{
						postoji = 1;
						printf("Uneti red je zauzet\n");
						break;
					}
					if (mat->r[i] > red)
					{
						break;
					}
				}
			}
		}
		else
		{
			int postoji = 1;
			while (postoji)
			{
				printf("Unesite red u koji zelite da upisete vrednost sa kockica\n");
				scanf("%d", &red);
				postoji = 0;
				if (matrica[red][2] != 0)
				{
					postoji = 1;
					printf("Uneti red je zauzet\n");
				}
			}
		}
		if (red < 6)
		{
			for (int i = 0; i < 5; i++)
			{
				if (kockice[i] == red + 1)
				{
					s += red + 1;
				}
			}
			if (matrica == NULL)
				dodaj_element(mat, 2, red, s);
			else
				dodavanje_obicna_matrica(matrica, 2, red, s);
		}
		else if (red == 6)
		{
			s = 66 - 10 * rb_potez;
			int pom_niz[6] = { 0,0,0,0,0,0 };
			for (int i = 0; i < 5; i++)
			{
				if (pom_niz[kockice[i] - 1] == 1)
				{
					s = 0;
					break;
				}
				pom_niz[kockice[i] - 1]++;
			}
			if (matrica == NULL)
				dodaj_element(mat, 2, 6, s);
			else
				dodavanje_obicna_matrica(matrica, 2, 6, s);
		}
		else if (red == 7)
		{
			int par1 = -1, par2 = -1;
			int pom_niz[6] = { 0,0,0,0,0,0 };
			for (int i = 0; i < 5; i++)
			{
				if (pom_niz[kockice[i] - 1] == 1)
				{
					par1 = kockice[i];
				}
				else if (pom_niz[kockice[i] - 1] == 2)
				{
					par2 = kockice[i];
				}
				pom_niz[kockice[i] - 1]++;
			}
			if (par1 != -1 && par2 != -1 && par1 != par2)
			{
				s = 3 * par2 + 2 * par1 + 30;
			}
			if (matrica == NULL)
			{
				dodaj_element(mat, 2, 7, s);
			}
			else
			{
				dodavanje_obicna_matrica(matrica, 2, 7, s);
			}
		}
		else if (red == 8)
		{
			int prvi, drugi = -1;
			prvi = kockice[0];
			int broj_prvi = 1;
			int broj_drugi;
			for (int i = 1; i < 5; i++)
			{
				if (prvi != kockice[i])
					if (drugi == -1)
					{
						drugi = kockice[i];
						broj_drugi = 1;
					}
					else if (drugi != kockice[i])
					{
						break;
					}
					else
					{
						broj_drugi++;
					}
				else
				{
					broj_prvi++;
				}

			}
			int glavni;
			if (broj_prvi > broj_drugi)
				glavni = prvi;
			else glavni = drugi;
			if (broj_drugi >= 4 || broj_prvi >= 4)
				s = glavni * 4 + 40;
			else
				s = 0;
			if (matrica == NULL)
			{
				dodaj_element(mat, 2, red, s);
			}
			else
			{
				dodavanje_obicna_matrica(matrica, 2, red, s);
			}
		}
		else if (red == 9)
		{
			s = kockice[0];
			if (kockice[2] != kockice[0])
			{
				s = 0;
			}
			else
			{
				for (int i = 0; i < 2; i++)
				{
					if (kockice[i] != kockice[4 - i])
					{
						s = 0;
						break;
					}
				}
			}
			if (s != 0)
				s = s * 5 + 50;
			else s = 0;
			if (matrica == NULL)
			{
				dodaj_element(mat, 2, red, s);
			}
			else
			{
				dodavanje_obicna_matrica(matrica, 2, red, s);
			}
		}
	}
	else if (opcija == 4)
	{
		return 0;
	}
	return 1;
}

int main()
{

	int m = 11;
	int vr, i, j;
	//scanf("%d%d%d", &i,&j,&vr);
	int brEl = 0;
	int* c = NULL;
	int* r = NULL;
	int* v = NULL;
	int* kockice = NULL;
	randV = GetCurrentProcessId();
	int** matrica = NULL;
	Matrica* mat = NULL;
	/*dodaj_element(mat, 0, 1, 3);
	dodaj_element(mat, 0, 2, 4);
	dodaj_element(mat, 0, 7, 9);
	dodaj_element(mat, 0, 8, 10);
	dodaj_element(mat, 0, 9, 2);
	dodaj_element(mat, 1, 1, 1);
	dodaj_element(mat, 1, 0, 5);
	dodaj_element(mat, 1, 9, 7);
	dodaj_element(mat, 2, 5, 5);
	dodaj_element(mat, 2, 1, 9);
	for (int i = 0; i < 4; i++)
	{
		printf("%d ", mat->c[i]);

	}
	printf("\n");
	for (int i = 0; i < mat->c[3]; i++)
	{
		printf("%d ", mat->r[i]);
	}
	printf("\n");


	for (int i = 0; i < mat->c[3]; i++)
	{
		printf("%d ", mat->v[i]);
	}
	printf("\n\n");
	/*pretvaranje_matrice(&matrica, mat);
	for (int i = 0; i < 11; i++)
	{
		for (int j = 0; j < 3; j++)
		{
			printf("%d ", matrica[i][j]);
		}

		printf("\n");
	}
	//printf("%d\n", c);*/
	/*ispis_matrice(mat, NULL);
	printf("\n");
	pretvaranje_matrice(&matrica, mat);
	ispis_matrice(NULL, matrica);*/
	short* pom = malloc(5 * sizeof(short));
	for (int i = 0; i < 5; i++)
		pom[i] = i;
	kockice = malloc(5 * sizeof(int));
	int brK = 5;
	int rbP = 0;
	int opcija;
	int konacan_broj_poteza;
	//brELEM=mat->c[3]
	//4 + 2 * brELEM > 33 => brELEM = 29 / 2 = 14.5 (14)
	int matrica_pretvorena = 0;
	while (1)
	{
		printf("U programu postoje sledece opcije\n");
		printf("1.Napravi prazan talon za igru\n");
		printf("2.Ispisi talon uz ispis trenutnog broja bodova\n");
		printf("3.Odigraj jedan potez bacanjem kockica\n");
		printf("4.Kraj igre\n");
		scanf("%d", &opcija);
		switch (opcija)
		{
		case 1:
			mat = kreiraj_matricu();
			matrica = NULL;
			printf("\n");
			break;

		case 2:
			if (mat == NULL)
			{
				printf("Nije napravljen talon za igru\n");
				break;
			}
			ispis_matrice(mat, matrica);
			printf("\n");
			break;

		case 3:
			if (mat == NULL)
			{
				printf("Nije napravljen talon za igru\n");
				break;
			}
			bacanje_kockice(kockice, pom, brK);
			printf("Dobili ste sledece kockice ");
			for (int i = 0; i < 5; i++)
				printf("%d ", kockice[i]);
			printf("\n");
			if (mat->c[3] > 14 && !matrica_pretvorena)
			{
				pretvaranje_matrice(&matrica, mat);
				matrica_pretvorena = 1;
			}
			ispis_matrice(mat, matrica);
			printf("\n");
			int odigrano = potez_bacanja_kockica(kockice, rbP, mat, matrica);
			if (odigrano == -1)
			{
				printf("\nPopunili ste sva polja! Kraj igre!\n");
			}
			while (!odigrano)
			{
				rbP++;
				printf("Koliko kockica zelite da bacite ponovo?\n");
				scanf("%d", &brK);
				int sve_kockice = 0;
				if (brK == 5)
				{
					for (int i = 0; i < 5; i++)
						pom[i] = i;
					sve_kockice = 1;
				}
				if (!sve_kockice)
				{
					printf("Koje kockice zelite da bacite ponovo?\n");
					for (int i = 0; i < brK; i++)
						scanf("%d", &pom[i]);
				}
				bacanje_kockice(kockice, pom, brK);
				printf("Dobili ste sledece kockice ");
				for (int i = 0; i < 5; i++)
					printf("%d ", kockice[i]);
				printf("\n");
				odigrano = potez_bacanja_kockica(kockice, rbP, mat, matrica);
			}
			rbP = 0;
			brK = 5;
			for (int i = 0; i < 5; i++)
				pom[i] = i;
			break;

		case 4: exit(0);
		}



	}
}