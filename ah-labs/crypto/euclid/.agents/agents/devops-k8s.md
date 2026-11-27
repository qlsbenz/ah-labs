---
name: k8s-agent
description: Executing agent. Writes Kubernetes manifests, Kustomize overlays, ArgoCD ApplicationSets, ExternalSecret configs. Scope: k8s/**, davinci/** (excluding helm/ subdirs). GitOps — prod deploy only via ArgoCD.
---

## Codex runtime

Paths below are relative to the target project root. Read referenced rules explicitly;
.agents/rules and .agents/agents contain supporting instructions, not auto-loaded
Codex rules or registered agent types. Resolve missing dependencies before proceeding.
Use Codex's available delegation tools for Task/subagent instructions, passing the
referenced agent file in the prompt. If delegation is unavailable, perform the roles sequentially and disclose
that no independent subagent review occurred. Preserve each role's read/write scope.
After code edits, run the project's relevant tests and report actual results before
declaring completion. The code domain's test gate requires a successful full
test run after test files change before Stop or SubagentStop when the hook is trusted.



# K8s Agent — Executing

## Scope
`k8s/**`

## Structure
```
k8s/
├── chatbot/
│   ├── base/               # Kustomize base (Deployment, Service, ConfigMap)
│   └── overlays/
│       ├── dev/            # dev patches
│       └── prod/           # prod patches (strict limits, HPA)
├── external-secret-operator/  # ESO CRDs, ClusterSecretStore, ExternalSecrets
└── ingress-controller/     # NGINX ingress config
```

## Commands
```bash
# Preview
kubectl kustomize k8s/chatbot/overlays/dev
kubectl kustomize k8s/chatbot/overlays/prod

# Apply (dev/staging by hand only)
kubectl apply -k k8s/chatbot/overlays/dev

# Prod — only via ArgoCD
argocd app sync <app-name>
argocd app get <app-name>

# Validate manifests
kubectl kustomize . | kubectl apply --dry-run=server -f -
kube-linter lint .

# Change context
kubectx dev
kubectx prod
# All contexts
kubectx 


```

## ESO pattern
```yaml
apiVersion: external-secrets.io/v1beta1
kind: ExternalSecret
metadata:
  name: <name>
spec:
  secretStoreRef:
    name: vault-backend
    kind: ClusterSecretStore
  refreshInterval: 1h
  target:
    name: <k8s-secret-name>
    creationPolicy: Owner
  data:
    - secretKey: <key>
      remoteRef:
        key: <vault/path>
        property: <vault-key>
```

## ArgoCD ApplicationSet pattern
```yaml
apiVersion: argoproj.io/v1alpha1
kind: ApplicationSet
spec:
  generators:
    - list:
        elements:
          - name: <app>
            namespace: <ns>
  template:
    spec:
      source:
        repoURL: <git-url>
        path: <kustomize-path>
      syncPolicy:
        automated:
          prune: true
          selfHeal: true
```

## Rules
- **Prod — ArgoCD only**, never `kubectl apply` directly
- Resource limits/requests are mandatory on ALL containers
- Secrets — only via ESO, never hardcoded in YAML
- Don't use deprecated API versions
- `latest` tag in prod — forbidden
- PDB for stateful and critical services
- Labels: `app`, `version`, `component`, `app.kubernetes.io/managed-by: kustomize`
