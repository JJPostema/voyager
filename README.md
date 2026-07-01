# Voyager 2 simulator

C++ simulator that mimics the GF256 Reed-Solomon encoding/decoding and convolutional encoding/Viterbi decoding used by Voyager 2. Four colour filters are chosen to mimic the original data: blue, violet, green and orange. Planets are photographed once through each filter, encoded in 2 steps (Reed-Solomon and convolutional), transmitted through space, and then received and decoded on Earth.
Error bursts are user-defined in

`
for (int f = 0; f < 4; ++f) {
        simulateBurstErrors(transmitted[f], number_of_bursts, length_of_bursts);
    }
`

To build, simply run `make clean && make` and run the executable `./voyager`. The reconstructed image is saved in `final.jpg`.

## Source
[1] Recent Advances in Coding Theory for Near Error-Free Communications. K.M. Cheung et al. 1991.
