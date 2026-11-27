#ifndef SMARTFALL_MODEL_H
#define SMARTFALL_MODEL_H
// emlearn 0.23.2, inline, 8-bit leaf probabilities
// !!! This file is generated using emlearn !!!

    #include <stdint.h>
    

static inline int32_t fall_model_tree_0(const double *features, int32_t features_length) {
          if (features[4] < -0.6518549919128417) {
              if (features[7] < 0.29568460583686834) {
                  if (features[13] < 93.0795021057129) {
                      if (features[0] < -1.4992699623107908) {
                          return 0;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[3] < 0.07351782172918321) {
                          return 0;
                      } else {
                          if (features[20] < -259.771499633789) {
                              return 0;
                          } else {
                              if (features[9] < 0.7559800148010255) {
                                  return 0;
                              } else {
                                  return 1;
                              }
                          }
                      }
                  }
              } else {
                  if (features[21] < 236.1435012817383) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          } else {
              return 0;
          }
        }
        

static inline int32_t fall_model_tree_1(const double *features, int32_t features_length) {
          if (features[11] < 0.04818359017372132) {
              if (features[16] < -132.49999999999997) {
                  return 0;
              } else {
                  return 0;
              }
          } else {
              if (features[2] < -0.9722898602485656) {
                  return 0;
              } else {
                  if (features[6] < -0.4525421261787414) {
                      return 0;
                  } else {
                      if (features[5] < -0.057005000300705426) {
                          if (features[12] < -73.73500061035155) {
                              return 0;
                          } else {
                              return 1;
                          }
                      } else {
                          return 1;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_2(const double *features, int32_t features_length) {
          if (features[11] < 0.04818359017372132) {
              return 0;
          } else {
              if (features[3] < 0.38364499807357794) {
                  if (features[17] < 150.7164993286133) {
                      if (features[9] < 1.065429985523224) {
                          return 0;
                      } else {
                          if (features[3] < 0.07886628434062005) {
                              return 0;
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      return 0;
                  }
              } else {
                  if (features[3] < 0.39395846426486975) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_3(const double *features, int32_t features_length) {
          if (features[3] < 0.09820102527737619) {
              if (features[21] < 0.47249999642372137) {
                  if (features[0] < -1.008910000324249) {
                      return 1;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[1] < -1.0037849545478819) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[9] < 1.026854991912842) {
                  if (features[20] < -484.86299133300776) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[21] < 258.39950561523443) {
                      if (features[6] < -0.8487428724765776) {
                          return 0;
                      } else {
                          return 1;
                      }
                  } else {
                      if (features[13] < 87.21050262451173) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_4(const double *features, int32_t features_length) {
          if (features[4] < -0.6684550046920775) {
              if (features[4] < -1.7694099545478819) {
                  return 0;
              } else {
                  if (features[15] < 12.45662832260132) {
                      if (features[1] < 0.6397700160741807) {
                          return 0;
                      } else {
                          return 1;
                      }
                  } else {
                      if (features[10] < 0.40318900346755987) {
                          return 0;
                      } else {
                          if (features[19] < 6.486833333969117) {
                              return 0;
                          } else {
                              if (features[16] < -56.46350097656249) {
                                  return 2;
                              } else {
                                  return 0;
                              }
                          }
                      }
                  }
              }
          } else {
              return 0;
          }
        }
        

static inline int32_t fall_model_tree_5(const double *features, int32_t features_length) {
          if (features[7] < 0.049375899136066444) {
              if (features[7] < 0.0016879487084224822) {
                  return 0;
              } else {
                  return 0;
              }
          } else {
              if (features[11] < 0.04818359017372132) {
                  return 0;
              } else {
                  if (features[4] < -1.821529984474182) {
                      if (features[22] < -61.442037582397454) {
                          return 0;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[20] < -273.49099731445307) {
                          return 0;
                      } else {
                          if (features[16] < -54.66450119018554) {
                              if (features[13] < 77.97249984741212) {
                                  return 0;
                              } else {
                                  return 2;
                              }
                          } else {
                              return 0;
                          }
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_6(const double *features, int32_t features_length) {
          if (features[7] < 0.06423089653253557) {
              if (features[5] < -0.24132999777793882) {
                  if (features[9] < 1.065429985523224) {
                      return 0;
                  } else {
                      if (features[12] < -41.00600051879882) {
                          return 1;
                      } else {
                          return 0;
                      }
                  }
              } else {
                  return 0;
              }
          } else {
              if (features[20] < -253.41499328613278) {
                  if (features[23] < 28.928679466247562) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[3] < 0.0951867923140526) {
                      return 0;
                  } else {
                      if (features[4] < -0.6513649821281432) {
                          if (features[11] < 0.06981872022151948) {
                              return 0;
                          } else {
                              return 1;
                          }
                      } else {
                          if (features[5] < -0.00023999996483325956) {
                              return 0;
                          } else {
                              return 0;
                          }
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_7(const double *features, int32_t features_length) {
          if (features[22] < -42.07816314697265) {
              if (features[21] < 157.37799453735354) {
                  return 1;
              } else {
                  if (features[21] < 202.54549407958987) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[2] < -0.9707304835319518) {
                  if (features[15] < 0.2743461579084397) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[10] < 0.49931913614273077) {
                      if (features[11] < 0.047604231163859374) {
                          return 0;
                      } else {
                          if (features[6] < -0.4168821275234222) {
                              return 0;
                          } else {
                              if (features[17] < 126.7529983520508) {
                                  return 1;
                              } else {
                                  return 0;
                              }
                          }
                      }
                  } else {
                      if (features[9] < 0.6217050254344941) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_8(const double *features, int32_t features_length) {
          if (features[0] < -1.6901850104331968) {
              if (features[23] < 34.53411483764649) {
                  if (features[2] < -0.9993804693222045) {
                      return 0;
                  } else {
                      if (features[20] < -259.771499633789) {
                          return 0;
                      } else {
                          return 1;
                      }
                  }
              } else {
                  if (features[9] < 0.4461649954319001) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[16] < -127.86599731445311) {
                  if (features[8] < -0.09630998969078063) {
                      return 0;
                  } else {
                      return 1;
                  }
              } else {
                  return 0;
              }
          }
        }
        

static inline int32_t fall_model_tree_9(const double *features, int32_t features_length) {
          if (features[12] < -30.319999694824215) {
              if (features[21] < 98.67399978637697) {
                  if (features[11] < 0.06389858946204187) {
                      if (features[9] < 0.27087500691413885) {
                          return 0;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[7] < 0.062204997986555106) {
                          return 0;
                      } else {
                          if (features[2] < -0.8879152536392211) {
                              return 1;
                          } else {
                              return 1;
                          }
                      }
                  }
              } else {
                  if (features[1] < 0.24401999264955523) {
                      return 0;
                  } else {
                      if (features[8] < -0.2532950043678283) {
                          return 0;
                      } else {
                          return 1;
                      }
                  }
              }
          } else {
              if (features[23] < 0.06014102697372437) {
                  return 0;
              } else {
                  return 0;
              }
          }
        }
        

static inline int32_t fall_model_tree_10(const double *features, int32_t features_length) {
          if (features[9] < 1.3518049716949465) {
              if (features[7] < 0.11379730701446535) {
                  return 0;
              } else {
                  if (features[23] < 15.361564159393312) {
                      return 1;
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[20] < -253.41499328613278) {
                  if (features[18] < -55.867786407470696) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  return 1;
              }
          }
        }
        

static inline int32_t fall_model_tree_11(const double *features, int32_t features_length) {
          if (features[7] < 0.049375899136066444) {
              if (features[19] < 0.06108974479138852) {
                  return 0;
              } else {
                  return 0;
              }
          } else {
              if (features[18] < -6.9153873920440665) {
                  if (features[23] < 34.53411483764649) {
                      if (features[1] < -0.4996300041675567) {
                          return 0;
                      } else {
                          if (features[3] < 0.08102025464177133) {
                              return 0;
                          } else {
                              if (features[18] < -7.885687351226806) {
                                  return 1;
                              } else {
                                  return 3;
                              }
                          }
                      }
                  } else {
                      return 0;
                  }
              } else {
                  if (features[9] < 1.3243399858474734) {
                      return 0;
                  } else {
                      if (features[3] < 0.2879702597856522) {
                          if (features[17] < 187.713005065918) {
                              return 1;
                          } else {
                              return 0;
                          }
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_12(const double *features, int32_t features_length) {
          if (features[22] < -38.040399551391594) {
              if (features[17] < 162.30200195312503) {
                  return 1;
              } else {
                  if (features[13] < 129.16149902343753) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[0] < -1.9497050046920774) {
                  if (features[19] < 19.55716705322266) {
                      if (features[11] < 0.0726284645497799) {
                          return 0;
                      } else {
                          return 1;
                      }
                  } else {
                      return 0;
                  }
              } else {
                  if (features[14] < 15.716837406158449) {
                      return 0;
                  } else {
                      if (features[1] < 0.11645499523729087) {
                          if (features[20] < -218.21649932861325) {
                              return 0;
                          } else {
                              return 0;
                          }
                      } else {
                          return 1;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_13(const double *features, int32_t features_length) {
          if (features[7] < 0.04935064166784287) {
              return 0;
          } else {
              if (features[10] < 0.40357074141502386) {
                  if (features[16] < -247.51549530029294) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[10] < 0.6539885103702546) {
                      if (features[4] < -2.0854499936103816) {
                          return 0;
                      } else {
                          if (features[0] < -0.9855949878692626) {
                              if (features[13] < 93.0795021057129) {
                                  return 0;
                              } else {
                                  return 2;
                              }
                          } else {
                              if (features[11] < 0.03219153825193644) {
                                  return 0;
                              } else {
                                  return 0;
                              }
                          }
                      }
                  } else {
                      if (features[23] < 4.357461452484132) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_14(const double *features, int32_t features_length) {
          if (features[15] < 19.261704444885257) {
              if (features[18] < -8.657799720764158) {
                  if (features[5] < -0.017819999484345313) {
                      if (features[6] < -0.4210477620363235) {
                          return 0;
                      } else {
                          if (features[1] < -0.44091500341892237) {
                              return 0;
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      return 0;
                  }
              } else {
                  return 0;
              }
          } else {
              if (features[10] < 0.40318900346755987) {
                  if (features[9] < 0.2636700123548508) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[11] < 0.2773037105798722) {
                      if (features[20] < -259.771499633789) {
                          return 0;
                      } else {
                          if (features[16] < -77.98799896240233) {
                              return 1;
                          } else {
                              if (features[11] < 0.03485525585711003) {
                                  return 0;
                              } else {
                                  return 0;
                              }
                          }
                      }
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_15(const double *features, int32_t features_length) {
          if (features[9] < 1.3248299956321719) {
              if (features[11] < 0.04806153848767281) {
                  return 0;
              } else {
                  if (features[23] < 6.844500064849854) {
                      if (features[14] < 0.49003751575946813) {
                          return 1;
                      } else {
                          return 0;
                      }
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[21] < 204.32949829101565) {
                  return 1;
              } else {
                  if (features[20] < -500.96049499511713) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_16(const double *features, int32_t features_length) {
          if (features[2] < -0.9700986146926879) {
              return 0;
          } else {
              if (features[11] < 0.04769795015454293) {
                  if (features[9] < 0.24634000658988955) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[4] < -2.2786899805068965) {
                      if (features[14] < -40.8581371307373) {
                          return 0;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[8] < 0.4293200075626374) {
                          if (features[19] < 6.448935985565186) {
                              return 0;
                          } else {
                              if (features[14] < 20.4040002822876) {
                                  return 1;
                              } else {
                                  return 4;
                              }
                          }
                      } else {
                          if (features[21] < 45.899499893188484) {
                              return 0;
                          } else {
                              return 0;
                          }
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_17(const double *features, int32_t features_length) {
          if (features[1] < 0.13964999467134478) {
              if (features[0] < -1.9450650215148924) {
                  if (features[2] < -0.9993804693222045) {
                      return 0;
                  } else {
                      return 1;
                  }
              } else {
                  return 0;
              }
          } else {
              if (features[4] < -1.8256850242614744) {
                  if (features[8] < -1.1842049956321714) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[20] < -67.89649868011473) {
                      if (features[7] < 0.3354801237583161) {
                          return 1;
                      } else {
                          return 0;
                      }
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_18(const double *features, int32_t features_length) {
          if (features[22] < -40.2050495147705) {
              if (features[23] < 35.54020500183106) {
                  return 1;
              } else {
                  if (features[4] < -3.0166000127792354) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[11] < 0.053460383787751205) {
                  if (features[15] < 0.17279487103223803) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[20] < -144.69499588012692) {
                      return 0;
                  } else {
                      if (features[5] < -0.04211500007659196) {
                          if (features[15] < 11.166769027709963) {
                              return 0;
                          } else {
                              return 0;
                          }
                      } else {
                          return 1;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_19(const double *features, int32_t features_length) {
          if (features[9] < 1.1501449942588808) {
              if (features[18] < -9.021012306213377) {
                  if (features[10] < 0.40357074141502386) {
                      return 0;
                  } else {
                      if (features[2] < -0.9413328766822814) {
                          return 1;
                      } else {
                          return 0;
                      }
                  }
              } else {
                  return 0;
              }
          } else {
              if (features[4] < -1.9650849699974058) {
                  if (features[11] < 0.1689979508519173) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[19] < 35.56594848632813) {
                      if (features[15] < 14.114679336547853) {
                          return 0;
                      } else {
                          return 1;
                      }
                  } else {
                      if (features[6] < -0.4985531270503997) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_20(const double *features, int32_t features_length) {
          if (features[9] < 1.1501449942588808) {
              if (features[11] < 0.04818359017372132) {
                  return 0;
              } else {
                  if (features[21] < 200.4570007324219) {
                      if (features[0] < -1.6391599774360655) {
                          return 1;
                      } else {
                          return 0;
                      }
                  } else {
                      return 0;
                  }
              }
          } else {
              if (features[4] < -1.9650849699974058) {
                  if (features[14] < -39.1393871307373) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[17] < 195.45749664306643) {
                      if (features[15] < 4.38710242509842) {
                          return 0;
                      } else {
                          if (features[1] < -0.05517499521374702) {
                              if (features[1] < -0.31774999201297754) {
                                  return 1;
                              } else {
                                  return 0;
                              }
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      if (features[18] < 2.37350007891655) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_21(const double *features, int32_t features_length) {
          if (features[3] < 0.0951867923140526) {
              if (features[22] < -44.94892501831054) {
                  return 1;
              } else {
                  return 0;
              }
          } else {
              if (features[10] < 0.3985078781843186) {
                  return 0;
              } else {
                  if (features[4] < -2.0854499936103816) {
                      if (features[16] < -196.06750488281247) {
                          return 0;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[11] < 0.0394125645980239) {
                          return 0;
                      } else {
                          if (features[23] < 5.8762948513031015) {
                              return 1;
                          } else {
                              return 1;
                          }
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_22(const double *features, int32_t features_length) {
          if (features[4] < -0.6518549919128417) {
              if (features[20] < -256.38749694824213) {
                  if (features[1] < -0.5823999941349028) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[3] < 0.08159320428967477) {
                      return 0;
                  } else {
                      if (features[0] < -2.747560024261474) {
                          return 0;
                      } else {
                          if (features[11] < 0.04533487185835839) {
                              return 0;
                          } else {
                              if (features[10] < 0.3741822540760041) {
                                  return 0;
                              } else {
                                  return 1;
                              }
                          }
                      }
                  }
              }
          } else {
              return 0;
          }
        }
        

static inline int32_t fall_model_tree_23(const double *features, int32_t features_length) {
          if (features[1] < 0.13964999467134478) {
              return 0;
          } else {
              if (features[7] < 0.32728871703147894) {
                  if (features[23] < 9.773282051086428) {
                      return 0;
                  } else {
                      if (features[2] < -1.0699799656867979) {
                          return 0;
                      } else {
                          if (features[18] < 30.07318782806397) {
                              if (features[9] < 1.1400150060653689) {
                                  return 0;
                              } else {
                                  return 1;
                              }
                          } else {
                              return 0;
                          }
                      }
                  }
              } else {
                  if (features[10] < 0.14792812615633014) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_24(const double *features, int32_t features_length) {
          if (features[11] < 0.053235257044434554) {
              return 0;
          } else {
              if (features[23] < 32.09901237487794) {
                  if (features[3] < 0.07842243462800981) {
                      return 0;
                  } else {
                      if (features[12] < -29.359499931335446) {
                          if (features[9] < 0.7116700112819673) {
                              return 0;
                          } else {
                              if (features[10] < 0.3751374930143357) {
                                  return 0;
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          return 0;
                      }
                  }
              } else {
                  if (features[18] < -61.253873825073235) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_25(const double *features, int32_t features_length) {
          if (features[1] < -0.45556499063968653) {
              if (features[11] < 0.0014992307405918839) {
                  return 0;
              } else {
                  return 0;
              }
          } else {
              if (features[23] < 6.7744998931884775) {
                  return 0;
              } else {
                  if (features[19] < 30.071923255920414) {
                      if (features[23] < 33.60892295837403) {
                          if (features[5] < -0.26598999649286265) {
                              return 0;
                          } else {
                              if (features[11] < 0.047817051410675056) {
                                  return 0;
                              } else {
                                  return 2;
                              }
                          }
                      } else {
                          if (features[4] < -4.02978491783142) {
                              return 0;
                          } else {
                              return 0;
                          }
                      }
                  } else {
                      if (features[3] < 0.3693061470985413) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_26(const double *features, int32_t features_length) {
          if (features[7] < 0.057949872687459) {
              if (features[23] < 0.06014102697372437) {
                  return 0;
              } else {
                  return 0;
              }
          } else {
              if (features[21] < 260.42700195312506) {
                  if (features[11] < 0.053460383787751205) {
                      if (features[22] < -44.23018836975097) {
                          return 0;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[3] < 0.0799308978021145) {
                          return 0;
                      } else {
                          if (features[10] < 0.3985078781843186) {
                              return 0;
                          } else {
                              if (features[11] < 0.3014705181121827) {
                                  return 1;
                              } else {
                                  return 0;
                              }
                          }
                      }
                  }
              } else {
                  if (features[0] < -4.599605083465575) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_27(const double *features, int32_t features_length) {
          if (features[10] < 0.44983875751495367) {
              return 0;
          } else {
              if (features[23] < 6.7744998931884775) {
                  if (features[19] < 0.05758974328637124) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[3] < 0.37780128419399267) {
                      if (features[3] < 0.1052275635302067) {
                          return 0;
                      } else {
                          if (features[20] < -259.771499633789) {
                              return 0;
                          } else {
                              return 1;
                          }
                      }
                  } else {
                      if (features[12] < -181.29599761962888) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_28(const double *features, int32_t features_length) {
          if (features[3] < 0.08159320428967477) {
              return 0;
          } else {
              if (features[13] < 93.09450149536134) {
                  return 0;
              } else {
                  if (features[10] < 0.4278378784656525) {
                      if (features[18] < -17.341438293457028) {
                          return 0;
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[20] < -259.10099792480463) {
                          return 0;
                      } else {
                          if (features[16] < -57.134000778198235) {
                              return 1;
                          } else {
                              return 0;
                          }
                      }
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_29(const double *features, int32_t features_length) {
          if (features[16] < -82.51549911499022) {
              if (features[9] < 0.7915050089359285) {
                  if (features[21] < 74.29850006103517) {
                      return 0;
                  } else {
                      return 0;
                  }
              } else {
                  if (features[23] < 42.00007820129395) {
                      if (features[12] < -262.042495727539) {
                          return 0;
                      } else {
                          return 1;
                      }
                  } else {
                      if (features[13] < 89.90850067138673) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          } else {
              if (features[4] < -1.0773950219154356) {
                  if (features[6] < -0.46953138709068293) {
                      return 0;
                  } else {
                      return 1;
                  }
              } else {
                  if (features[3] < 0.0010606410214677455) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static inline int32_t fall_model_tree_30(const double *features, int32_t features_length) {
          if (features[4] < -0.6665049791336058) {
              if (features[6] < -0.5936097502708434) {
                  return 0;
              } else {
                  if (features[23] < 34.84017944335938) {
                      if (features[16] < -56.75300025939941) {
                          if (features[3] < 0.08159320428967477) {
                              return 0;
                          } else {
                              if (features[11] < 0.04533487185835839) {
                                  return 0;
                              } else {
                                  return 1;
                              }
                          }
                      } else {
                          return 0;
                      }
                  } else {
                      if (features[22] < -52.41799926757812) {
                          return 0;
                      } else {
                          return 0;
                      }
                  }
              }
          } else {
              if (features[0] < -2.63488495349884) {
                  return 0;
              } else {
                  return 0;
              }
          }
        }
        

static inline int32_t fall_model_tree_31(const double *features, int32_t features_length) {
          if (features[11] < 0.04818359017372132) {
              if (features[16] < -132.49999999999997) {
                  return 0;
              } else {
                  return 0;
              }
          } else {
              if (features[15] < 36.019834518432624) {
                  if (features[21] < 258.39950561523443) {
                      if (features[5] < -0.269285000860691) {
                          return 0;
                      } else {
                          if (features[6] < -0.5959742367267608) {
                              return 0;
                          } else {
                              if (features[3] < 0.07349564135074617) {
                                  return 0;
                              } else {
                                  return 2;
                              }
                          }
                      }
                  } else {
                      return 0;
                  }
              } else {
                  if (features[20] < -500.96049499511713) {
                      return 0;
                  } else {
                      return 0;
                  }
              }
          }
        }
        

static const uint8_t fall_model_leaves[10] = { 255, 0, 0, 255, 1, 253, 6, 248, 4, 250 };

int32_t fall_model_predict(const double *features, int32_t features_length) {

        float out[2] = {0.0f,};

        int offset = 0;

        offset = 2*fall_model_tree_0(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_1(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_2(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_3(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_4(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_5(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_6(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_7(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_8(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_9(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_10(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_11(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_12(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_13(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_14(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_15(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_16(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_17(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_18(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_19(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_20(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_21(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_22(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_23(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_24(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_25(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_26(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_27(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_28(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_29(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_30(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_31(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    
        // argmax over probabilities
        int32_t most_voted_class = -1;
        float most_voted_proba = 0.0f;
        for (int32_t i=0; i<2; i++) {

            if (out[i] > most_voted_proba) {
                most_voted_class = i;
                most_voted_proba = out[i];
            }
        }
        return most_voted_class;
    }
    

int fall_model_predict_proba(const double *features, int32_t features_length, float *out, int out_length) {

        int offset = 0;

        for (int i=0; i<out_length; i++) {
            out[i] = 0.0f;
        }

        offset = 2*fall_model_tree_0(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_1(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_2(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_3(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_4(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_5(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_6(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_7(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_8(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_9(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_10(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_11(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_12(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_13(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_14(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_15(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_16(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_17(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_18(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_19(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_20(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_21(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_22(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_23(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_24(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_25(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_26(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_27(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_28(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_29(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_30(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    offset = 2*fall_model_tree_31(features, features_length);
            for (int i=0; i<2; i++) { out[i] += (fall_model_leaves[offset+i]/255.0f); }
        
    
        // compute mean
        for (int i=0; i<out_length; i++) {
            out[i] = out[i] / 32;
        }
        return 0;
    }
#endif
