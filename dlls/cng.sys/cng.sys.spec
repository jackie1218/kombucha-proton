@ stdcall BCryptAddContextFunctionProvider(long wstr long wstr wstr long) bcrypt.BCryptAddContextFunctionProvider
@ stdcall BCryptCloseAlgorithmProvider(ptr long) bcrypt.BCryptCloseAlgorithmProvider
@ stdcall BCryptCreateHash(ptr ptr ptr long ptr long long) bcrypt.BCryptCreateHash
@ stdcall BCryptCreateMultiHash(ptr ptr long ptr long ptr long long) bcrypt.BCryptCreateMultiHash
@ stdcall BCryptDecrypt(ptr ptr long ptr ptr long ptr long ptr long) bcrypt.BCryptDecrypt
@ stdcall BCryptDeriveKey(ptr wstr ptr ptr long ptr long) bcrypt.BCryptDeriveKey
@ stdcall BCryptDeriveKeyCapi(ptr ptr ptr long long) bcrypt.BCryptDeriveKeyCapi
@ stdcall BCryptDeriveKeyPBKDF2(ptr ptr long ptr long int64 ptr long long) bcrypt.BCryptDeriveKeyPBKDF2
@ stdcall BCryptDestroyHash(ptr) bcrypt.BCryptDestroyHash
@ stdcall BCryptDestroyKey(ptr) bcrypt.BCryptDestroyKey
@ stdcall BCryptDestroySecret(ptr) bcrypt.BCryptDestroySecret
@ stdcall BCryptDuplicateHash(ptr ptr ptr long long) bcrypt.BCryptDuplicateHash
@ stdcall BCryptDuplicateKey(ptr ptr ptr long long) bcrypt.BCryptDuplicateKey
@ stdcall BCryptEncrypt(ptr ptr long ptr ptr long ptr long ptr long) bcrypt.BCryptEncrypt
@ stdcall BCryptEnumAlgorithms(long ptr ptr long) bcrypt.BCryptEnumAlgorithms
@ stdcall BCryptEnumProviders(wstr ptr ptr long) bcrypt.BCryptEnumProviders
@ stdcall BCryptExportKey(ptr ptr wstr ptr long ptr long) bcrypt.BCryptExportKey
@ stdcall BCryptFinalizeKeyPair(ptr long) bcrypt.BCryptFinalizeKeyPair
@ stdcall BCryptFinishHash(ptr ptr long long) bcrypt.BCryptFinishHash
@ stdcall BCryptFreeBuffer(ptr) bcrypt.BCryptFreeBuffer
@ stdcall BCryptGenRandom(ptr ptr long long) bcrypt.BCryptGenRandom
@ stdcall BCryptGenerateKeyPair(ptr ptr long long) bcrypt.BCryptGenerateKeyPair
@ stdcall BCryptGenerateSymmetricKey(ptr ptr ptr long ptr long long) bcrypt.BCryptGenerateSymmetricKey
@ stdcall BCryptGetFipsAlgorithmMode(ptr) bcrypt.BCryptGetFipsAlgorithmMode
@ stdcall BCryptGetProperty(ptr wstr ptr long ptr long) bcrypt.BCryptGetProperty
@ stdcall BCryptHash(ptr ptr long ptr long ptr long) bcrypt.BCryptHash
@ stdcall BCryptHashData(ptr ptr long long) bcrypt.BCryptHashData
@ stdcall BCryptImportKey(ptr ptr wstr ptr ptr long ptr long long) bcrypt.BCryptImportKey
@ stdcall BCryptImportKeyPair(ptr ptr wstr ptr ptr long long) bcrypt.BCryptImportKeyPair
@ stdcall BCryptKeyDerivation(ptr ptr ptr long ptr long) bcrypt.BCryptKeyDerivation
@ stdcall BCryptOpenAlgorithmProvider(ptr wstr wstr long) bcrypt.BCryptOpenAlgorithmProvider
@ stdcall BCryptProcessMultiOperations(ptr long ptr long long) bcrypt.BCryptProcessMultiOperations
@ stdcall BCryptRegisterConfigChangeNotify(ptr) bcrypt.BCryptRegisterConfigChangeNotify
@ stdcall BCryptRegisterProvider(wstr long ptr) bcrypt.BCryptRegisterProvider
@ stdcall BCryptResolveProviders(wstr long wstr wstr long long ptr ptr) bcrypt.BCryptResolveProviders
@ stdcall BCryptSecretAgreement(ptr ptr ptr long) bcrypt.BCryptSecretAgreement
@ stdcall BCryptSetProperty(ptr wstr ptr long long) bcrypt.BCryptSetProperty
@ stdcall BCryptSignHash(ptr ptr ptr long ptr long ptr long) bcrypt.BCryptSignHash
@ stdcall BCryptUnregisterConfigChangeNotify(ptr) bcrypt.BCryptUnregisterConfigChangeNotify
@ stdcall BCryptUnregisterProvider(wstr) bcrypt.BCryptUnregisterProvider
@ stdcall BCryptVerifySignature(ptr ptr ptr long ptr long long) bcrypt.BCryptVerifySignature
@ stub CngGetFipsAlgorithmMode
@ stub EntropyPoolTriggerReseedForIum
@ stub EntropyProvideData
@ stub EntropyRegisterCallback
@ stub EntropyRegisterSource
@ stub EntropyUnregisterSource
@ stdcall SslDecrementProviderReferenceCount(ptr) ncrypt.SslDecrementProviderReferenceCount
@ stdcall SslDecryptPacket(ptr ptr ptr long ptr long ptr int64 long) ncrypt.SslDecryptPacket
@ stdcall SslEncryptPacket(ptr ptr ptr long ptr long ptr int64 long long) ncrypt.SslEncryptPacket
@ stdcall SslExportKey(ptr ptr wstr ptr long ptr long) ncrypt.SslExportKey
@ stdcall SslExportKeyingMaterial(ptr ptr str ptr long ptr long ptr long long) ncrypt.SslExportKeyingMaterial
@ stdcall SslFreeObject(ptr long) ncrypt.SslFreeObject
@ stdcall SslImportKey(ptr ptr wstr ptr long long) ncrypt.SslImportKey
@ stdcall SslIncrementProviderReferenceCount(ptr) ncrypt.SslIncrementProviderReferenceCount
@ stdcall SslLookupCipherLengths(ptr long long long ptr long long) ncrypt.SslLookupCipherLengths
@ stdcall SslLookupCipherSuiteInfo(ptr long long long ptr long) ncrypt.SslLookupCipherSuiteInfo
@ stdcall SslOpenProvider(ptr wstr long) ncrypt.SslOpenProvider
@ stub SymCrypt802_11SaeCustomCommitCreate
@ stub SymCrypt802_11SaeCustomCommitProcess
@ stub SymCrypt802_11SaeCustomDestroy
@ stub SymCrypt802_11SaeCustomInit
@ stub SystemPrng
