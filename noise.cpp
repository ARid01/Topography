class Noise
{
    int* p;
    unsigned int seed;

public:
    Noise(unsigned int seed)
    {
        Initialize2D(seed);
    }
    ~Noise() {
        delete[] p;
    }

    void Initialize2D(unsigned int s)
    {
        seed = s;

        int* permutation = new int[256];
        for (int i = 0; i < 256; i++)
        {
            permutation[i] = i;
        }

        for (int i = 0; i < 256; i++)
        {
            int swapIndex = NextInt(256);
            int tmp = permutation[i];
            permutation[i] = permutation[swapIndex];
            permutation[swapIndex] = tmp;
        }

        p = new int[512];
        for (int i = 0; i < 512; i++)
        {
            p[i] = permutation[i % 256];
        }

        delete[] permutation;
    }
    double NormalizeCoord(double coord)
    {
        return coord + 1000000;
    }

    int NextInt(int max)
    {
        seed = (seed * 1664525u + 1013904223u);
        return (int)(seed % (unsigned int)max);
    }

    //Fade function as defined by Ken Perlin, eases coordinate values
    double Fade(double t)
    {
        return t * t * t * (t * (t * 6 - 15) + 10);
    }

    //Linear interpolation
    double Lerp(double t, double a, double b)
    {
        return a + t * (b - a);
    }

    double Grad(int hash, double x, double y)
    {
        int h = hash & 15;

        //Convert lower 4 bits of hash into 12 gradient directions
        double u = h < 8 ? x : y;
        double v = h < 4 ? y : (h == 12 || h == 14 ? x : 0);
        return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
    }

    double Noise2D(double x, double y, int octaves, double persistence)
    {
        x = NormalizeCoord(x);
        y = NormalizeCoord(y);

        double total = 0;
        double freq = 1.0;
        double amp = 1.0;
        double maxAmp = 0;

        for (int i = 0; i < octaves; i++)
        {
            total += Noise2DBase(x * freq, y * freq) * amp;

            maxAmp += amp;

            amp *= persistence;
            freq *= 2;
        }

        return total / maxAmp;
    }

    //Return perlin noise value in the range [-1, 1] for given 2D coordinates
    double Noise2DBase(double x, double y)
    {
        x = NormalizeCoord(x);
        y = NormalizeCoord(y);

        //Find unit grid cell containing point
        int X = (int)(x) & 255;
        int Y = (int)(y) & 255;

        //Relative x, y in cell
        x -= (int)(x);
        y -= (int)(y);

        double u = Fade(x);
        double v = Fade(y);

        int aa = p[p[X] + Y];
        int ab = p[p[X] + Y + 1];
        int ba = p[p[X + 1] + Y];
        int bb = p[p[X + 1] + Y + 1];

        double gradAA = Grad(aa, x, y);
        double gradBA = Grad(ba, x - 1, y);
        double gradAB = Grad(ab, x, y - 1);
        double gradBB = Grad(bb, x - 1, y - 1);

        double lerpX1 = Lerp(u, gradAA, gradBA);
        double lerpX2 = Lerp(u, gradAB, gradBB);
        double result = Lerp(v, lerpX1, lerpX2);

        return result;
    }
};
