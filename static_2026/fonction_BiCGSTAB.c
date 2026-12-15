#define PRINCIPAL 0
#include "4c19.h"

typedef struct { int from, to; } RCMEdge;

static int comparer_aretes_rcm(const void *pa, const void *pb)
{
	const RCMEdge *a = (const RCMEdge *)pa, *b = (const RCMEdge *)pb;
	if (a->from != b->from) return (a->from < b->from) ? -1 : 1;
	if (a->to != b->to) return (a->to < b->to) ? -1 : 1;
	return 0;
}

/* Build a node-level RCM order from the current nonzero matrix graph. */
static int *ordre_rcm_noeuds(int n, int *nb_noeuds)
{
	static int *ordre_cache = NULL;
	static int nb_cache = 0;
	RCMEdge *aretes = NULL;
	int *degre = NULL, *debut = NULL, *voisins = NULL, *ordre = NULL;
	int *file = NULL, *candidats = NULL, *inverse = NULL;
	unsigned char *visite = NULL;
	size_t cap = 0, ne = 0, uniques = 0, idx;
	int i, j, ni, nj, u, v, k, debut_comp, nb_cand, pos, tmp;
	int nn = NOMBRE_NOEUDS;

	if (ordre_cache != NULL && nb_cache == nn) { *nb_noeuds = nn; return ordre_cache; }
	free(ordre_cache); ordre_cache = NULL; nb_cache = 0;
	for (i = 1; i <= n; ++i) {
		for (j = rang[4][i]; j <= rang[2][i]; ++j) {
			if (j < 1 || j > n || j == i || ze[i][eca - i + j] == 0.0) continue;
			ni = (i - 1) / 3; nj = (j - 1) / 3;
			if (ni == nj) continue;
			if (ne + 2 > cap) {
				size_t newcap = cap ? cap * 2 : 4096;
				RCMEdge *grown;
				while (newcap < ne + 2) newcap *= 2;
				grown = (RCMEdge *)realloc(aretes, newcap * sizeof(RCMEdge));
				if (grown == NULL) { free(aretes); return NULL; }
				aretes = grown; cap = newcap;
			}
			aretes[ne++] = (RCMEdge){ni, nj};
			aretes[ne++] = (RCMEdge){nj, ni};
		}
	}
	if (ne > 1) qsort(aretes, ne, sizeof(RCMEdge), comparer_aretes_rcm);
	for (idx = 0; idx < ne; ++idx)
		if (idx == 0 || aretes[idx].from != aretes[idx-1].from || aretes[idx].to != aretes[idx-1].to)
			aretes[uniques++] = aretes[idx];
	degre = (int *)calloc((size_t)nn, sizeof(int));
	debut = (int *)calloc((size_t)nn + 1, sizeof(int));
	voisins = (int *)malloc((uniques ? uniques : 1) * sizeof(int));
	ordre = (int *)malloc((size_t)nn * sizeof(int));
	file = (int *)malloc((size_t)nn * sizeof(int));
	candidats = (int *)malloc((size_t)nn * sizeof(int));
	inverse = (int *)malloc((size_t)nn * sizeof(int));
	visite = (unsigned char *)calloc((size_t)nn, sizeof(unsigned char));
	if (!degre || !debut || !voisins || !ordre || !file || !candidats || !inverse || !visite) goto fail;
	for (idx = 0; idx < uniques; ++idx) ++degre[aretes[idx].from];
	for (i = 0; i < nn; ++i) debut[i+1] = debut[i] + degre[i];
	for (idx = 0; idx < uniques; ++idx) voisins[idx] = aretes[idx].to;
	free(aretes); aretes = NULL;
	pos = 0;
	for (debut_comp = 0; debut_comp < nn; ) {
		int root = -1;
		for (i = 0; i < nn; ++i)
			if (!visite[i] && (root < 0 || degre[i] < degre[root])) root = i;
		if (root < 0) break;
		visite[root] = 1; file[0] = root; k = 1;
		for (u = 0; u < k; ++u) {
			v = file[u]; ordre[pos++] = v;
			nb_cand = 0;
			for (idx = (size_t)debut[v]; idx < (size_t)debut[v+1]; ++idx) {
				int w = voisins[idx];
				if (visite[w]) continue;
				visite[w] = 1;
				j = nb_cand++;
				while (j > 0 && degre[candidats[j-1]] > degre[w]) {
					candidats[j] = candidats[j-1]; --j;
				}
				candidats[j] = w;
			}
			for (j = 0; j < nb_cand; ++j) file[k++] = candidats[j];
		}
		debut_comp += k;
	}
	for (i = 0; i < nn / 2; ++i) { tmp = ordre[i]; ordre[i] = ordre[nn-1-i]; ordre[nn-1-i] = tmp; }
	for (i = 0; i < nn; ++i) inverse[ordre[i]] = i;
	(void)inverse;
	ordre_cache = ordre; nb_cache = nn; *nb_noeuds = nn;
	free(degre); free(debut); free(voisins); free(file); free(candidats); free(inverse); free(visite);
	return ordre_cache;
fail:
	free(aretes); free(degre); free(debut); free(voisins); free(ordre); free(file);
	free(candidats); free(inverse); free(visite);
	return NULL;
}

/* Apply an ILU(0) factorization stored in the same band layout as ze. */
static void appliquer_ilu0(int n, int eca, int stride, const int *bas,
		const int *haut, const double *lu, const unsigned char *motif,
		const double *b, double *x)
{
	int i, j;
	double valeur;
	for (i = 1; i <= n; ++i) {
		valeur = b[i];
		for (j = bas[i]; j < i; ++j) {
			int col = eca - i + j;
			size_t pos = (size_t)i * stride + col;
			if (motif[pos]) valeur -= lu[pos] * x[j];
		}
		x[i] = valeur;
	}
	for (i = n; i >= 1; --i) {
		valeur = x[i];
		for (j = i + 1; j <= haut[i]; ++j) {
			int col = eca - i + j;
			size_t pos = (size_t)i * stride + col;
			if (motif[pos]) valeur -= lu[pos] * x[j];
		}
		x[i] = valeur / lu[(size_t)i * stride + eca];
	}
}

/* BiCGSTAB for the nonsymmetric band matrix stored in ze.  The program uses
 * one-based indexing, including for all Krylov work vectors. */
static void resoudre_bicgstab(const double *rhs, double *solution)
{
	int i, j, k, jmin, jmax, iter, n = 3 * NOMBRE_NOEUDS;
	int max_iter, stride, ilu_ok = 1;
	double *mem, *r, *r0, *p, *v, *s, *t, *phat, *shat;
	double *lu, *echelle_ligne;
	int *bas, *haut;
	unsigned char *motif;
	double rho, rho_old = 1.0, alpha = 1.0, omega = 1.0;
	double beta, norm_b = 0.0, norm_r, tol = 1.0e-8;
	double tmp, pivot;

	if (n <= 0) return;
	max_iter = (n > 10000) ? 100000 : 10 * n;
	if (max_iter < 1000) max_iter = 1000;
	mem = (double *) calloc((size_t) 8 * (n + 1), sizeof(double));
	if (mem == NULL) {
		fprintf(stderr, "fonction_BiCGSTAB: allocation memoire impossible\n");
		exit(EXIT_FAILURE);
	}
	r = mem; r0 = r + n + 1; p = r0 + n + 1; v = p + n + 1;
	s = v + n + 1; t = s + n + 1; phat = t + n + 1; shat = phat + n + 1;
	stride = 2 * eca + 1;
	lu = (double *) calloc(((size_t)n + 1) * stride, sizeof(double));
	motif = (unsigned char *) calloc(((size_t)n + 1) * stride, sizeof(unsigned char));
	bas = (int *) calloc((size_t)n + 1, sizeof(int));
	haut = (int *) calloc((size_t)n + 1, sizeof(int));
	echelle_ligne = (double *) calloc((size_t)n + 1, sizeof(double));
	if (lu == NULL || motif == NULL || bas == NULL || haut == NULL || echelle_ligne == NULL) {
		fprintf(stderr, "fonction_BiCGSTAB: allocation ILU(0) impossible\n");
		free(mem); free(lu); free(motif); free(bas); free(haut); free(echelle_ligne);
		exit(EXIT_FAILURE);
	}

	/* Copy the current matrix and its existing nonzero pattern. */
	for (i = 1; i <= n; ++i) {
		bas[i] = rang[4][i];
		haut[i] = rang[2][i];
		if (bas[i] < 1) bas[i] = 1;
		if (bas[i] < i - eca + 1) bas[i] = i - eca + 1;
		if (haut[i] > n) haut[i] = n;
		if (haut[i] > i + eca) haut[i] = i + eca;
		for (j = bas[i]; j <= haut[i]; ++j) {
			int col = eca - i + j;
			size_t pos = (size_t)i * stride + col;
			double aij = ze[i][col];
			lu[pos] = aij;
			if (aij != 0.0 || j == i) motif[pos] = 1;
			if (fabs(aij) > echelle_ligne[i]) echelle_ligne[i] = fabs(aij);
		}
	}

	/* ILU(0): eliminate only where the original matrix has a stored entry. */
	for (i = 1; i <= n && ilu_ok; ++i) {
		for (j = bas[i]; j < i; ++j) {
			int col_ij = eca - i + j;
			size_t pos_ij = (size_t)i * stride + col_ij;
			if (!motif[pos_ij]) continue;
			pivot = lu[(size_t)j * stride + eca];
			if (fabs(pivot) <= 1.0e-14 * echelle_ligne[j]) { ilu_ok = 0; break; }
			lu[pos_ij] /= pivot;
			for (k = j + 1; k <= haut[i] && k <= haut[j]; ++k) {
				int col_ik = eca - i + k;
				int col_jk = eca - j + k;
				size_t pos_ik = (size_t)i * stride + col_ik;
				size_t pos_jk = (size_t)j * stride + col_jk;
				if (motif[pos_ik] && motif[pos_jk])
					lu[pos_ik] -= lu[pos_ij] * lu[pos_jk];
			}
		}
		pivot = lu[(size_t)i * stride + eca];
		if (fabs(pivot) <= 1.0e-14 * echelle_ligne[i]) ilu_ok = 0;
	}
	if (!ilu_ok)
		fprintf(stderr, "BiCGSTAB: pivot ILU(0) trop petit, preconditionnement diagonal utilise\n");

	/* Initial guess x=0; retain wa as the force vector. */
	for (i = 1; i <= n; ++i) {
		solution[i] = 0.0;
		r[i] = r0[i] = rhs[i];
		norm_b += rhs[i] * rhs[i];
	}
	norm_b = sqrt(norm_b);
	if (norm_b == 0.0) {
		free(mem); free(lu); free(motif); free(bas); free(haut); free(echelle_ligne);
		return;
	}

	for (iter = 1; iter <= max_iter; ++iter) {
		double norm_s = 0.0;
		rho = 0.0;
		for (i = 1; i <= n; ++i) rho += r0[i] * r[i];
		if (fabs(rho) < 1.0e-300 || fabs(omega) < 1.0e-300) break;
		beta = (rho / rho_old) * (alpha / omega);
		for (i = 1; i <= n; ++i) p[i] = r[i] + beta * (p[i] - omega * v[i]);

		/* Apply ILU(0), with diagonal scaling as a breakdown fallback. */
		if (ilu_ok) appliquer_ilu0(n, eca, stride, bas, haut, lu, motif, p, phat);
		else for (i = 1; i <= n; ++i) phat[i] =
			(fabs(ze[i][eca]) > 1.0e-300) ? p[i] / ze[i][eca] : p[i];
		for (i = 1; i <= n; ++i) {
			tmp = 0.0;
			jmin = rang[4][i];
			jmax = rang[2][i];
			if (jmin < 1) jmin = 1;
			if (jmin < i - eca + 1) jmin = i - eca + 1;
			if (jmax > n) jmax = n;
			if (jmax > i + eca) jmax = i + eca;
			for (j = jmin; j <= jmax; ++j)
				tmp += ze[i][eca - i + j] * phat[j];
			v[i] = tmp;
		}
		tmp = 0.0;
		for (i = 1; i <= n; ++i) tmp += r0[i] * v[i];
		if (fabs(tmp) < 1.0e-300) break;
		alpha = rho / tmp;
		for (i = 1; i <= n; ++i) { s[i] = r[i] - alpha * v[i]; norm_s += s[i] * s[i]; }
		if (sqrt(norm_s) <= tol * norm_b) {
			for (i = 1; i <= n; ++i) solution[i] += alpha * phat[i];
			free(mem); free(lu); free(motif); free(bas); free(haut); free(echelle_ligne);
			return;
		}
		if (ilu_ok) appliquer_ilu0(n, eca, stride, bas, haut, lu, motif, s, shat);
		else for (i = 1; i <= n; ++i) shat[i] =
			(fabs(ze[i][eca]) > 1.0e-300) ? s[i] / ze[i][eca] : s[i];
		for (i = 1; i <= n; ++i) {
			tmp = 0.0;
			jmin = rang[4][i];
			jmax = rang[2][i];
			if (jmin < 1) jmin = 1;
			if (jmin < i - eca + 1) jmin = i - eca + 1;
			if (jmax > n) jmax = n;
			if (jmax > i + eca) jmax = i + eca;
			for (j = jmin; j <= jmax; ++j)
				tmp += ze[i][eca - i + j] * shat[j];
			t[i] = tmp;
		}
		tmp = 0.0; norm_r = 0.0;
		for (i = 1; i <= n; ++i) { tmp += t[i] * s[i]; norm_r += t[i] * t[i]; }
		if (norm_r < 1.0e-300) break;
		omega = tmp / norm_r;
		norm_r = 0.0;
		for (i = 1; i <= n; ++i) {
			solution[i] += alpha * phat[i] + omega * shat[i];
			r[i] = s[i] - omega * t[i];
			norm_r += r[i] * r[i];
		}
		if (sqrt(norm_r) <= tol * norm_b) {
			free(mem); free(lu); free(motif); free(bas); free(haut); free(echelle_ligne);
			return;
		}
		rho_old = rho;
	}
	fprintf(stderr, "BiCGSTAB: convergence non atteinte apres %d iterations (N=%d)\n", iter - 1, n);
	free(mem); free(lu); free(motif); free(bas); free(haut); free(echelle_ligne);
}

void fonction_BiCGSTAB(void)
{
	int n = 3 * NOMBRE_NOEUDS, nb_noeuds = 0;
	int i, j, vieux_eca = eca, nouveau_eca = 1;
	int *ordre, *inverse, *bas_old, *haut_old;
	double **ze_old = ze, **ze_nouveau = NULL;
	double *stockage = NULL, *rhs = NULL, *solution = NULL;
	size_t stride_stockage = (size_t)2 * DIM3 + 1;
	int utilise_rcm = 0;

	ordre = ordre_rcm_noeuds(n, &nb_noeuds);
	bas_old = (int *)malloc(((size_t)n + 1) * sizeof(int));
	haut_old = (int *)malloc(((size_t)n + 1) * sizeof(int));
	inverse = (int *)malloc((size_t)(nb_noeuds > 0 ? nb_noeuds : 1) * sizeof(int));
	rhs = (double *)calloc((size_t)n + 1, sizeof(double));
	solution = (double *)calloc((size_t)n + 1, sizeof(double));
	if (bas_old == NULL || haut_old == NULL || inverse == NULL || rhs == NULL || solution == NULL) {
		fprintf(stderr, "fonction_BiCGSTAB: allocation RCM impossible\n");
		exit(EXIT_FAILURE);
	}
	for (i = 1; i <= n; ++i) { bas_old[i] = rang[4][i]; haut_old[i] = rang[2][i]; }
	if (ordre != NULL)
		for (i = 0; i < nb_noeuds; ++i) inverse[ordre[i]] = i;

	if (ordre != NULL && nb_noeuds == NOMBRE_NOEUDS) {
		int ancienne_largeur = 0;
		int bande_ok = 1;
		for (i = 1; i <= n; ++i) {
			int w = rang[2][i] - i;
			if (i - rang[4][i] > w) w = i - rang[4][i];
			if (w > ancienne_largeur) ancienne_largeur = w;
		}
		for (i = 1; i <= n; ++i)
			for (j = rang[4][i]; j <= rang[2][i]; ++j)
				if (j >= 1 && j <= n && ze[i][eca - i + j] != 0.0) {
					int ni = 3 * inverse[(i - 1) / 3] + (i - 1) % 3 + 1;
					int nj = 3 * inverse[(j - 1) / 3] + (j - 1) % 3 + 1;
					int d = ni - nj;
					if (d < 0) d = -d;
					if (d + 1 > nouveau_eca) nouveau_eca = d + 1;
				}
		if (nouveau_eca < ancienne_largeur + 1 && nouveau_eca <= DIM3) {
			ze_nouveau = (double **)malloc(((size_t)n + 1) * sizeof(double *));
			stockage = (double *)calloc(((size_t)n + 1) * stride_stockage, sizeof(double));
			if (ze_nouveau != NULL && stockage != NULL) {
				for (i = 0; i <= n; ++i) ze_nouveau[i] = stockage + (size_t)i * stride_stockage;
				for (i = 1; i <= n; ++i) {
					int ni = 3 * inverse[(i - 1) / 3] + (i - 1) % 3 + 1;
					rhs[ni] = wa[i];
					for (j = bas_old[i]; j <= haut_old[i]; ++j) {
						int nj, col;
						double aij = ze_old[i][vieux_eca - i + j];
						if (j < 1 || j > n || aij == 0.0) continue;
						nj = 3 * inverse[(j - 1) / 3] + (j - 1) % 3 + 1;
						col = nouveau_eca - ni + nj;
						if (col < 1 || col > 2 * nouveau_eca) { bande_ok = 0; break; }
						ze_nouveau[ni][col] += aij;
					}
					if (!bande_ok) break;
				}
				if (bande_ok) {
					for (i = 1; i <= n; ++i) rang[2][i] = rang[4][i] = i;
					for (i = 1; i <= n; ++i)
						for (j = 1; j <= 2 * nouveau_eca; ++j)
							if (ze_nouveau[i][j] != 0.0) {
								int col = i + j - nouveau_eca;
								if (col < rang[4][i]) rang[4][i] = col;
								if (col > rang[2][i]) rang[2][i] = col;
							}
					ze = ze_nouveau; eca = nouveau_eca; utilise_rcm = 1;
				}
			}
		}
	}

	if (!utilise_rcm) {
		for (i = 1; i <= n; ++i) rhs[i] = wa[i];
		for (i = 1; i <= n; ++i) { rang[4][i] = bas_old[i]; rang[2][i] = haut_old[i]; }
	}
	resoudre_bicgstab(rhs, solution);
	if (utilise_rcm) {
		for (i = 1; i <= n; ++i) {
			int old_dof = 3 * ordre[(i - 1) / 3] + (i - 1) % 3 + 1;
			wv[old_dof] = solution[i];
		}
		ze = ze_old; eca = vieux_eca;
		for (i = 1; i <= n; ++i) { rang[4][i] = bas_old[i]; rang[2][i] = haut_old[i]; }
	} else {
		for (i = 1; i <= n; ++i) wv[i] = solution[i];
	}
	free(ze_nouveau); free(stockage); free(rhs); free(solution);
	free(inverse); free(bas_old); free(haut_old);
}

